// Export analysis evidence, not validated recovered source.
// @category GPM2
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.ReferenceIterator;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;
import java.io.IOException;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;

public class ExportBaseline extends GhidraScript {
    private PrintWriter writer(Path root, String name) throws Exception {
        return new PrintWriter(Files.newBufferedWriter(root.resolve(name), StandardCharsets.UTF_8));
    }

    private long parseHexAddress(String text) {
        String value = text.toLowerCase();
        if (value.startsWith("0x")) {
            return Long.parseUnsignedLong(value.substring(2), 16);
        }
        return Long.parseUnsignedLong(value, 16);
    }

    public void run() throws Exception {
        Path root = Paths.get(getScriptArgs()[0]);
        long entry = parseHexAddress(getScriptArgs()[1]);
        Files.createDirectories(root);
        try (PrintWriter out = writer(root, "analysis-options.tsv")) {
            out.println("option\tvalue");
            java.util.Map<String, String> options = getCurrentAnalysisOptionsAndValues(currentProgram);
            for (String key : new java.util.TreeSet<String>(options.keySet())) {
                out.println(key + "\t" + options.get(key));
            }
        }
        try (PrintWriter out = writer(root, "program.txt")) {
            out.println("sha256=" + currentProgram.getExecutableSHA256());
            out.println("language=" + currentProgram.getLanguageID());
            out.println("compiler=" + currentProgram.getCompilerSpec().getCompilerSpecID());
            out.println("image_base=" + currentProgram.getImageBase());
            out.println("entry_va=0x" + Long.toHexString(entry));
            out.println("Addresses in exports are virtual addresses (VA).");
        }
        try (PrintWriter out = writer(root, "memory.tsv")) {
            out.println("name\tstart_va\tend_va\tread\twrite\texecute");
            for (MemoryBlock block : currentProgram.getMemory().getBlocks()) {
                out.printf("%s\t%s\t%s\t%b\t%b\t%b%n", block.getName(), block.getStart(), block.getEnd(), block.isRead(), block.isWrite(), block.isExecute());
            }
        }
        try (PrintWriter out = writer(root, "functions.tsv")) {
            out.println("entry_va\tname\tbody_bytes\tsignature");
            for (Function function : currentProgram.getFunctionManager().getFunctions(true)) {
                out.printf("%s\t%s\t%d\t%s%n", function.getEntryPoint(), function.getName(), function.getBody().getNumAddresses(), function.getSignature());
            }
        }
        try (PrintWriter out = writer(root, "imports.tsv")) {
            out.println("external_address\tname");
            SymbolIterator symbols = currentProgram.getSymbolTable().getExternalSymbols();
            while (symbols.hasNext()) {
                Symbol symbol = symbols.next();
                out.println(symbol.getAddress() + "\t" + symbol.getName(true));
            }
        }
        try (PrintWriter strings = writer(root, "defined-strings.tsv"); PrintWriter xrefs = writer(root, "string-xrefs.tsv")) {
            strings.println("va\tvalue");
            xrefs.println("string_va\tstring_value\treferrer_va\treferrer_function\treference_type");
            for (Data data : currentProgram.getListing().getDefinedData(true)) {
                if (!data.hasStringValue()) {
                    continue;
                }
                String value = data.getDefaultValueRepresentation().replace("\t", "\\t").replace("\n", "\\n").replace("\r", "\\r");
                strings.println(data.getAddress() + "\t" + value);
                ReferenceIterator references = currentProgram.getReferenceManager().getReferencesTo(data.getAddress());
                while (references.hasNext()) {
                    Reference reference = references.next();
                    Function referrer = currentProgram.getFunctionManager().getFunctionContaining(reference.getFromAddress());
                    xrefs.println(data.getAddress() + "\t" + value + "\t" + reference.getFromAddress() + "\t" + (referrer == null ? "" : referrer.getEntryPoint() + " " + referrer.getName()) + "\t" + reference.getReferenceType());
                }
            }
        }
        try (PrintWriter out = writer(root, "function-calls.tsv")) {
            out.println("caller_va\tcaller_name\tinstruction_va\tcallee_address\tcallee_name\treference_type");
            for (Function function : currentProgram.getFunctionManager().getFunctions(true)) {
                for (Instruction instruction : currentProgram.getListing().getInstructions(function.getBody(), true)) {
                    if (!instruction.getFlowType().isCall()) {
                        continue;
                    }
                    for (Reference reference : instruction.getReferencesFrom()) {
                        Function callee = currentProgram.getFunctionManager().getFunctionAt(reference.getToAddress());
                        out.printf("%s\t%s\t%s\t%s\t%s\t%s%n", function.getEntryPoint(), function.getName(), instruction.getAddress(), reference.getToAddress(), callee == null ? "" : callee.getName(), reference.getReferenceType());
                    }
                }
            }
        }
        DecompInterface decompiler = new DecompInterface();
        try {
            if (!decompiler.openProgram(currentProgram)) {
                throw new IOException("Cannot open decompiler");
            }
            Function function = currentProgram.getFunctionManager().getFunctionAt(toAddr(entry));
            if (function == null) {
                throw new IOException("Missing function at entry " + Long.toHexString(entry));
            }
            try (PrintWriter asm = writer(root, "entry-disassembly.tsv"); PrintWriter refs = writer(root, "entry-references.tsv")) {
                asm.println("function_va\tinstruction_va\tinstruction");
                refs.println("from_va\tto_address\ttype");
                for (Instruction instruction : currentProgram.getListing().getInstructions(function.getBody(), true)) {
                    asm.println(function.getEntryPoint() + "\t" + instruction.getAddress() + "\t" + instruction);
                    for (Reference reference : instruction.getReferencesFrom()) {
                        refs.println(reference.getFromAddress() + "\t" + reference.getToAddress() + "\t" + reference.getReferenceType());
                    }
                }
            }
            DecompileResults result = decompiler.decompileFunction(function, 120, monitor);
            if (!result.decompileCompleted()) {
                throw new IOException(result.getErrorMessage());
            }
            try (PrintWriter out = writer(root, "entry-pseudo.c")) {
                out.println("/* UNVALIDATED GHIDRA PSEUDOCODE. VA 0x" + Long.toHexString(entry) + ". Not buildable recovered source. */");
                out.println(result.getDecompiledFunction().getC());
            }
        } finally {
            decompiler.dispose();
        }
    }
}
