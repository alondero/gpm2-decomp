// Export selected functions as unvalidated Ghidra pseudocode and assembly.
// @category GPM2
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.symbol.Reference;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;

public class ExportFunctions extends GhidraScript {
    private long hex(String text) {
        String value = text.toLowerCase();
        if (value.startsWith("0x")) {
            value = value.substring(2);
        }
        return Long.parseUnsignedLong(value, 16);
    }

    public void run() throws Exception {
        Path root = Paths.get(getScriptArgs()[0]);
        Files.createDirectories(root);
        DecompInterface decompiler = new DecompInterface();
        try {
            if (!decompiler.openProgram(currentProgram)) {
                throw new RuntimeException("Cannot open decompiler");
            }
            for (int index = 1; index < getScriptArgs().length; index++) {
                long entry = hex(getScriptArgs()[index]);
                Function function = currentProgram.getFunctionManager().getFunctionAt(toAddr(entry));
                if (function == null) {
                    throw new RuntimeException("Missing function at " + Long.toHexString(entry));
                }
                String stem = "fn_" + Long.toHexString(entry);
                try (PrintWriter asm = new PrintWriter(Files.newBufferedWriter(root.resolve(stem + ".asm.tsv"), StandardCharsets.UTF_8))) {
                    asm.println("function_va\tinstruction_va\tinstruction\treferences");
                    for (Instruction instruction : currentProgram.getListing().getInstructions(function.getBody(), true)) {
                        StringBuilder references = new StringBuilder();
                        for (Reference reference : instruction.getReferencesFrom()) {
                            if (references.length() != 0) {
                                references.append(';');
                            }
                            references.append(reference.getToAddress()).append(':').append(reference.getReferenceType());
                        }
                        asm.println(function.getEntryPoint() + "\t" + instruction.getAddress() + "\t" + instruction + "\t" + references);
                    }
                }
                DecompileResults result = decompiler.decompileFunction(function, 120, monitor);
                if (!result.decompileCompleted()) {
                    throw new RuntimeException(result.getErrorMessage());
                }
                try (PrintWriter out = new PrintWriter(Files.newBufferedWriter(root.resolve(stem + ".c"), StandardCharsets.UTF_8))) {
                    out.println("/* UNVALIDATED GHIDRA PSEUDOCODE. VA 0x" + Long.toHexString(entry) + ". Not buildable recovered source. */");
                    out.println(result.getDecompiledFunction().getC());
                }
            }
        } finally {
            decompiler.dispose();
        }
    }
}
