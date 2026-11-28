import argparse
import hashlib
import json
import os
from pathlib import Path
import platform
import shutil
import subprocess
import sys
from datetime import datetime

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.pe_inventory import PEImage, scan_strings

TARGET = ROOT / 'GPM2' / 'GPM2.EXE'
SHA256 = '266f214714b6a2d3396f969f0e142dc267b63d80beb255b9998f66ffcd253546'
DEFAULT_GHIDRA = Path('F:/src/cm0102-decompiled/tools/ghidra/ghidra_12.1.4_PUBLIC')
DEFAULT_JAVA_HOME = Path('C:/Program Files/Java/jdk-21.0.10')


def digest(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def write_tsv_exports(image, exports):
    (exports / 'pe.json').write_text(json.dumps(image.summary(), indent=2) + '\n', encoding='utf-8')
    with (exports / 'raw-strings.tsv').open('w', encoding='utf-8', newline='\n') as stream:
        stream.write('file_offset\trva\tva\tencoding\tvalue_json\n')
        for row in scan_strings(image.path):
            stream.write('0x%08x\t%s\t%s\t%s\t%s\n' % (
                row['file_offset'],
                '0x%08x' % row['rva'] if row['rva'] is not None else '',
                '0x%08x' % row['va'] if row['va'] is not None else '',
                row['encoding'], json.dumps(row['value'], ensure_ascii=False)
            ))
    with (exports / 'resource-strings.tsv').open('w', encoding='utf-8', newline='\n') as stream:
        stream.write('id\tblock\tindex\tlanguage\tvalue_json\n')
        for row in image.resource_strings():
            stream.write('%d\t%d\t%d\t%s\t%s\n' % (
                row['id'], row['block'], row['index'], row['language'], json.dumps(row['value'], ensure_ascii=False)
            ))


def main():
    parser = argparse.ArgumentParser(description='Hash-locked Ghidra baseline analysis for GPM2.EXE.')
    parser.add_argument('--output', type=Path, help='New output directory; existing paths are refused')
    parser.add_argument('--ghidra', type=Path, default=DEFAULT_GHIDRA)
    parser.add_argument('--java-home', type=Path, default=DEFAULT_JAVA_HOME)
    parser.add_argument('--analysis-timeout', type=int, default=1800)
    args = parser.parse_args()
    if digest(TARGET) != SHA256:
        raise SystemExit('Input hash mismatch; refusing analysis')
    ghidra = args.ghidra.resolve()
    launcher = ghidra / 'support' / 'analyzeHeadless.bat'
    java = args.java_home.resolve() / 'bin' / 'java.exe'
    if not launcher.is_file() or not java.is_file():
        raise SystemExit('Ghidra extraction incomplete or Java executable missing')
    if args.output:
        out = args.output.resolve()
    else:
        stamp = datetime.now().strftime('%Y%m%d-%H%M%S')
        out = (ROOT / 'analysis' / 'ghidra' / ('baseline-' + stamp)).resolve()
    out.mkdir(parents=True, exist_ok=False)
    copied = out / 'GPM2.EXE'
    shutil.copyfile(TARGET, copied)
    if digest(copied) != SHA256:
        raise SystemExit('Copy verification failed')
    exports = out / 'exports'
    exports.mkdir()
    image = PEImage(copied)
    write_tsv_exports(image, exports)
    env = os.environ.copy()
    env['JAVA_HOME'] = str(args.java_home.resolve())
    script_dir = ROOT / 'tools' / 'ghidra'
    command = [
        str(launcher), str(out), 'gpm2',
        '-import', str(copied), '-processor', 'x86:LE:32:default', '-cspec', 'windows',
        '-analysisTimeoutPerFile', str(args.analysis_timeout),
        '-scriptPath', str(script_dir), '-postScript', 'ExportBaseline.java', str(exports), '0x%x' % image.entry_va
    ]
    record = {
        'input': str(TARGET), 'input_sha256': SHA256, 'copy_sha256': digest(copied),
        'ghidra': str(ghidra), 'java_home': str(args.java_home.resolve()),
        'python': sys.version, 'platform': platform.platform(), 'command': command,
        'java_version': subprocess.run([str(java), '-version'], capture_output=True, text=True).stderr,
        'scripts': {
            'tools/analyze_baseline.py': digest(Path(__file__).resolve()),
            'tools/ghidra/ExportBaseline.java': digest(script_dir / 'ExportBaseline.java'),
            'tools/pe_inventory.py': digest(ROOT / 'tools' / 'pe_inventory.py')
        }
    }
    with (out / 'headless.log').open('w', encoding='utf-8') as log:
        result = subprocess.run(command, env=env, stdout=log, stderr=subprocess.STDOUT)
    record['exit_code'] = result.returncode
    record['preserved_input_sha256_after'] = digest(TARGET)
    record['outputs'] = {str(p.relative_to(exports)): digest(p) for p in sorted(exports.rglob('*')) if p.is_file()}
    (out / 'run.json').write_text(json.dumps(record, indent=2) + '\n', encoding='utf-8')
    required = [
        'analysis-options.tsv', 'pe.json', 'raw-strings.tsv', 'resource-strings.tsv', 'program.txt',
        'memory.tsv', 'defined-strings.tsv', 'string-xrefs.tsv', 'functions.tsv', 'imports.tsv',
        'function-calls.tsv', 'entry-disassembly.tsv', 'entry-references.tsv', 'entry-pseudo.c'
    ]
    missing = [name for name in required if not (exports / name).is_file()]
    if result.returncode or missing or digest(TARGET) != SHA256:
        raise SystemExit('Analysis failed; inspect %s missing=%s' % (out / 'headless.log', ', '.join(missing)))
    print('Analysis complete: %s' % out)


if __name__ == '__main__':
    main()
