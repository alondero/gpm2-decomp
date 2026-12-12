// Export unvalidated Ghidra pseudocode for every function in a virtual-address range.
// Arguments: output directory, first VA, end VA (exclusive). Existing files are kept.
// @category GPM2
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;

public class ExportAllPseudocode extends GhidraScript {
    private long hex(String text) {
        String value = text.toLowerCase();
        if (value.startsWith("0x")) {
            value = value.substring(2);
        }
        return Long.parseUnsignedLong(value, 16);
    }

    public void run() throws Exception {
        String[] args = getScriptArgs();
        Path root = Paths.get(args[0]);
        long first = hex(args[1]);
        long end = hex(args[2]);
        Files.createDirectories(root);
        DecompInterface decompiler = new DecompInterface();
        int written = 0, kept = 0, failed = 0;
        try {
            if (!decompiler.openProgram(currentProgram)) {
                throw new RuntimeException("Cannot open decompiler");
            }
            for (Function function : currentProgram.getFunctionManager().getFunctions(toAddr(first), true)) {
                long entry = function.getEntryPoint().getOffset();
                if (entry >= end) {
                    break;
                }
                Path target = root.resolve("fn_" + Long.toHexString(entry) + ".c");
                if (Files.exists(target)) {
                    kept++;
                    continue;
                }
                DecompileResults result = decompiler.decompileFunction(function, 120, monitor);
                if (!result.decompileCompleted() || result.getDecompiledFunction() == null) {
                    println("failed 0x" + Long.toHexString(entry) + ": " + result.getErrorMessage());
                    failed++;
                    continue;
                }
                try (PrintWriter out = new PrintWriter(Files.newBufferedWriter(target, StandardCharsets.UTF_8))) {
                    out.println("/* UNVALIDATED GHIDRA PSEUDOCODE. VA 0x" + Long.toHexString(entry) + ". Not buildable recovered source. */");
                    out.println(result.getDecompiledFunction().getC());
                }
                written++;
            }
        } finally {
            decompiler.dispose();
        }
        println("pseudocode export: written " + written + ", already present " + kept + ", failed " + failed);
    }
}
