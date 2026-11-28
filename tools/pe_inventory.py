import argparse
import hashlib
import json
import re
import struct
from datetime import datetime, timezone
from pathlib import Path

RESOURCE_TYPES = {
    1: 'CURSOR', 2: 'BITMAP', 3: 'ICON', 4: 'MENU', 5: 'DIALOG', 6: 'STRING',
    7: 'FONTDIR', 8: 'FONT', 9: 'ACCELERATOR', 10: 'RCDATA', 11: 'MESSAGETABLE',
    12: 'GROUP_CURSOR', 14: 'GROUP_ICON', 16: 'VERSION', 24: 'MANIFEST'
}
DEBUG_TYPES = {
    1: 'COFF', 2: 'CODEVIEW', 3: 'FPO', 4: 'MISC', 5: 'EXCEPTION', 6: 'FIXUP',
    7: 'OMAP_TO_SRC', 8: 'OMAP_FROM_SRC', 9: 'BORLAND'
}

class PEFormatError(ValueError):
    pass

class PEImage:
    def __init__(self, path):
        self.path = Path(path)
        self.data = self.path.read_bytes()
        if len(self.data) < 0x40 or self.data[:2] != b'MZ':
            raise PEFormatError('missing MZ header')
        self.pe_offset = struct.unpack_from('<I', self.data, 0x3c)[0]
        if self.data[self.pe_offset:self.pe_offset + 4] != b'PE\0\0':
            raise PEFormatError('missing PE signature')
        coff = self.pe_offset + 4
        fields = struct.unpack_from('<HHIIIHH', self.data, coff)
        (self.machine, self.section_count, self.timestamp, self.coff_symbol_pointer,
         self.coff_symbol_count, self.optional_size, self.characteristics) = fields
        self.optional_offset = coff + 20
        if struct.unpack_from('<H', self.data, self.optional_offset)[0] != 0x10b:
            raise PEFormatError('only PE32 optional headers are supported')
        self._parse_optional()
        self._parse_sections()

    def _parse_optional(self):
        o = self.optional_offset
        self.linker_version = (self.data[o + 2], self.data[o + 3])
        (self.size_of_code, self.size_of_initialized_data, self.size_of_uninitialized_data,
         self.entry_rva, self.base_of_code, self.base_of_data, self.image_base,
         self.section_alignment, self.file_alignment) = struct.unpack_from('<IIIIIIIII', self.data, o + 4)
        (self.major_os_version, self.minor_os_version, self.major_image_version,
         self.minor_image_version, self.major_subsystem_version,
         self.minor_subsystem_version) = struct.unpack_from('<HHHHHH', self.data, o + 40)
        (self.win32_version, self.size_of_image, self.size_of_headers,
         self.checksum) = struct.unpack_from('<IIII', self.data, o + 52)
        self.subsystem, self.dll_characteristics = struct.unpack_from('<HH', self.data, o + 68)
        (self.size_of_stack_reserve, self.size_of_stack_commit, self.size_of_heap_reserve,
         self.size_of_heap_commit, self.loader_flags, self.number_of_rva_and_sizes) = struct.unpack_from('<IIIIII', self.data, o + 72)
        self.entry_va = self.image_base + self.entry_rva
        self.data_directories = []
        for index in range(min(16, self.number_of_rva_and_sizes)):
            rva, size = struct.unpack_from('<II', self.data, o + 96 + index * 8)
            self.data_directories.append({'index': index, 'rva': rva, 'size': size})

    def _parse_sections(self):
        self.sections = []
        first = self.optional_offset + self.optional_size
        for index in range(self.section_count):
            pos = first + index * 40
            name = self.data[pos:pos + 8].rstrip(b'\0').decode('latin1')
            virtual_size, rva, raw_size, raw_offset, reloc_offset, line_offset, reloc_count, line_count, characteristics = struct.unpack_from('<IIIIIIHHI', self.data, pos + 8)
            self.sections.append({
                'index': index, 'name': name, 'virtual_size': virtual_size, 'rva': rva,
                'va': self.image_base + rva, 'raw_size': raw_size, 'raw_offset': raw_offset,
                'characteristics': characteristics
            })

    def rva_to_offset(self, rva):
        for section in self.sections:
            span = max(section['virtual_size'], section['raw_size'])
            if section['rva'] <= rva < section['rva'] + span:
                offset = section['raw_offset'] + rva - section['rva']
                if section['raw_offset'] <= offset < section['raw_offset'] + section['raw_size']:
                    return offset
        return None

    def file_offset_to_rva(self, offset):
        for section in self.sections:
            if section['raw_offset'] <= offset < section['raw_offset'] + section['raw_size']:
                return section['rva'] + offset - section['raw_offset']
        return None

    def read_c_string(self, offset, limit=4096):
        end = self.data.find(b'\0', offset, min(len(self.data), offset + limit))
        if end < 0:
            end = min(len(self.data), offset + limit)
        return self.data[offset:end].decode('latin1', 'replace')

    def directory(self, index):
        return self.data_directories[index] if index < len(self.data_directories) else {'rva': 0, 'size': 0}

    def imports(self):
        directory = self.directory(1)
        offset = self.rva_to_offset(directory['rva'])
        if offset is None:
            return []
        result = []
        for index in range(512):
            original_first_thunk, timestamp, forwarder_chain, name_rva, first_thunk = struct.unpack_from('<IIIII', self.data, offset + index * 20)
            if (original_first_thunk, timestamp, forwarder_chain, name_rva, first_thunk) == (0, 0, 0, 0, 0):
                break
            name_offset = self.rva_to_offset(name_rva)
            dll = self.read_c_string(name_offset) if name_offset is not None else ''
            thunk_rva = original_first_thunk or first_thunk
            thunk_offset = self.rva_to_offset(thunk_rva)
            entries = []
            if thunk_offset is not None:
                for thunk_index in range(4096):
                    value = struct.unpack_from('<I', self.data, thunk_offset + thunk_index * 4)[0]
                    if value == 0:
                        break
                    item = {'rva': first_thunk + thunk_index * 4, 'va': self.image_base + first_thunk + thunk_index * 4}
                    if value & 0x80000000:
                        item['ordinal'] = value & 0xffff
                    else:
                        hint_name_offset = self.rva_to_offset(value)
                        if hint_name_offset is not None:
                            item['hint'] = struct.unpack_from('<H', self.data, hint_name_offset)[0]
                            item['name'] = self.read_c_string(hint_name_offset + 2)
                    entries.append(item)
            result.append({'dll': dll, 'entries': entries})
        return result

    def debug_entries(self):
        directory = self.directory(6)
        offset = self.rva_to_offset(directory['rva'])
        if offset is None:
            return []
        entries = []
        for index in range(directory['size'] // 28):
            pos = offset + index * 28
            characteristics, timestamp, major, minor, kind, size, address, raw_offset = struct.unpack_from('<IIHHIIII', self.data, pos)
            payload = self.data[raw_offset:raw_offset + size]
            item = {
                'index': index, 'type': kind, 'type_name': DEBUG_TYPES.get(kind, 'UNKNOWN'),
                'timestamp': timestamp, 'size': size, 'address_of_raw_data': address,
                'pointer_to_raw_data': raw_offset
            }
            if kind == 2 and payload.startswith(b'NB10') and len(payload) >= 16:
                pdb = payload[16:].split(b'\0', 1)[0].decode('latin1', 'replace')
                item['codeview'] = {'signature': 'NB10', 'pdb_path': pdb}
            elif kind == 4 and len(payload) >= 12:
                exe = payload[12:].split(b'\0', 1)[0].decode('latin1', 'replace')
                item['misc'] = {'executable_name': exe}
            elif kind == 3:
                item['fpo'] = {'records': size // 16}
            entries.append(item)
        return entries

    def resources(self):
        directory = self.directory(2)
        root_rva = directory['rva']
        root_offset = self.rva_to_offset(root_rva)
        if root_offset is None:
            return []
        resource_section = next((s for s in self.sections if s['rva'] <= root_rva < s['rva'] + max(s['virtual_size'], s['raw_size'])), None)
        if resource_section is None:
            return []
        base = resource_section['raw_offset']
        results = []

        def entry_name(pos):
            value = struct.unpack_from('<I', self.data, pos)[0]
            if value & 0x80000000:
                name_pos = base + (value & 0x7fffffff)
                length = struct.unpack_from('<H', self.data, name_pos)[0]
                raw = self.data[name_pos + 2:name_pos + 2 + length * 2]
                return {'kind': 'name', 'name': raw.decode('utf-16le', 'replace')}
            return {'kind': 'id', 'id': value & 0xffff}

        def walk(dir_pos, parts):
            named, ids = struct.unpack_from('<HH', self.data, dir_pos + 12)
            count = named + ids
            for index in range(count):
                pos = dir_pos + 16 + index * 8
                name = entry_name(pos)
                target = struct.unpack_from('<I', self.data, pos + 4)[0]
                if target & 0x80000000:
                    walk(base + (target & 0x7fffffff), parts + [name])
                else:
                    data_pos = base + target
                    data_rva, size, codepage, reserved = struct.unpack_from('<IIII', self.data, data_pos)
                    payload_offset = self.rva_to_offset(data_rva)
                    payload = self.data[payload_offset:payload_offset + size] if payload_offset is not None else b''
                    item = {
                        'path': parts + [name], 'data_rva': data_rva, 'data_va': self.image_base + data_rva,
                        'size': size, 'codepage': codepage, 'reserved': reserved,
                        'payload_offset': payload_offset,
                        'sha256': hashlib.sha256(payload).hexdigest() if payload_offset is not None else None
                    }
                    results.append(item)

        walk(root_offset, [])
        return results

    def resource_summary(self):
        rows = []
        for resource in self.resources():
            path = resource['path'] + [{'kind': 'id', 'id': 0}, {'kind': 'id', 'id': 0}, {'kind': 'id', 'id': 0}]
            kind, name, language = path[0], path[1], path[2]
            row = dict(resource)
            row['type'] = kind
            row['type_name'] = RESOURCE_TYPES.get(kind.get('id'), 'UNKNOWN') if kind['kind'] == 'id' else kind['name']
            row['name'] = name
            row['language'] = language
            rows.append(row)
        return rows

    def resource_strings(self):
        strings = []
        for resource in self.resource_summary():
            if resource['type'].get('id') != 6 or resource['payload_offset'] is None:
                continue
            block = resource['name'].get('id')
            payload = self.data[resource['payload_offset']:resource['payload_offset'] + resource['size']]
            pos = 0
            for index in range(16):
                if pos + 2 > len(payload):
                    break
                length = struct.unpack_from('<H', payload, pos)[0]
                pos += 2
                raw = payload[pos:pos + length * 2]
                pos += length * 2
                if length:
                    strings.append({
                        'id': (block - 1) * 16 + index,
                        'block': block,
                        'index': index,
                        'language': resource['language'].get('id'),
                        'value': raw.decode('utf-16le', 'replace'),
                        'resource_rva': resource['data_rva'],
                        'resource_va': resource['data_va']
                    })
        return strings

    def summary(self):
        return {
            'path': str(self.path), 'sha256': hashlib.sha256(self.data).hexdigest(), 'bytes': len(self.data),
            'machine': self.machine, 'section_count': self.section_count,
            'timestamp': self.timestamp,
            'timestamp_utc': datetime.fromtimestamp(self.timestamp, timezone.utc).isoformat(),
            'characteristics': self.characteristics, 'linker_version': list(self.linker_version),
            'image_base': self.image_base, 'entry_rva': self.entry_rva, 'entry_va': self.entry_va,
            'subsystem': self.subsystem, 'size_of_image': self.size_of_image,
            'size_of_code': self.size_of_code, 'size_of_initialized_data': self.size_of_initialized_data,
            'size_of_uninitialized_data': self.size_of_uninitialized_data,
            'sections': self.sections, 'data_directories': self.data_directories,
            'imports': self.imports(), 'debug_entries': self.debug_entries(),
            'resources': self.resource_summary()
        }

def scan_strings(path, minimum=5):
    data = Path(path).read_bytes()
    image = PEImage(path)
    rows = []
    for encoding, pattern in [('ascii', rb'[\x20-\x7e]{%d,}' % minimum), ('utf-16le', rb'(?:[\x20-\x7e]\x00){%d,}' % minimum)]:
        for match in re.finditer(pattern, data):
            rva = image.file_offset_to_rva(match.start())
            text = match.group().decode(encoding)
            rows.append({'file_offset': match.start(), 'rva': rva, 'va': image.image_base + rva if rva is not None else None, 'encoding': encoding, 'value': text})
    return rows

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('exe', type=Path)
    parser.add_argument('--json', action='store_true')
    parser.add_argument('--strings', type=Path)
    parser.add_argument('--resource-strings', type=Path)
    args = parser.parse_args()
    image = PEImage(args.exe)
    if args.strings:
        with args.strings.open('w', encoding='utf-8', newline='\n') as stream:
            stream.write('file_offset\trva\tva\tencoding\tvalue_json\n')
            for row in scan_strings(args.exe):
                stream.write('0x%08x\t%s\t%s\t%s\t%s\n' % (
                    row['file_offset'],
                    '0x%08x' % row['rva'] if row['rva'] is not None else '',
                    '0x%08x' % row['va'] if row['va'] is not None else '',
                    row['encoding'], json.dumps(row['value'], ensure_ascii=False)
                ))
    if args.resource_strings:
        with args.resource_strings.open('w', encoding='utf-8', newline='\n') as stream:
            stream.write('id\tblock\tindex\tlanguage\tvalue_json\n')
            for row in image.resource_strings():
                stream.write('%d\t%d\t%d\t%s\t%s\n' % (row['id'], row['block'], row['index'], row['language'], json.dumps(row['value'], ensure_ascii=False)))
    if args.json:
        print(json.dumps(image.summary(), indent=2))
    else:
        print('%s: %d bytes sha256=%s' % (image.path, len(image.data), hashlib.sha256(image.data).hexdigest()))
        print('image_base=0x%08x entry_rva=0x%08x entry_va=0x%08x sections=%d' % (image.image_base, image.entry_rva, image.entry_va, image.section_count))
        print('imports=' + ', '.join(item['dll'] for item in image.imports()))

if __name__ == '__main__':
    main()
