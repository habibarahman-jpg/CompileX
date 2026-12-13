const compileBtn = document.getElementById("compileBtn");
const codeEditor = document.getElementById("codeEditor");

const panels = {
    lexical: document.getElementById("lexicalOutput"),
    syntax: document.getElementById("syntaxOutput"),
    semantic: document.getElementById("semanticOutput"),
    intermediate: document.getElementById("intermediateOutput"),
    optimization: document.getElementById("optimizationOutput"),
    codegen: document.getElementById("codegenOutput")
};

compileBtn.addEventListener("click", async () => {
    const sourceCode = codeEditor.value;

    if (!sourceCode.trim()) {
        Object.values(panels).forEach(panel => {
            panel.textContent = "Please enter C code first.";
        });
        return;
    }

    Object.values(panels).forEach(panel => {
        panel.textContent = "Running...";
    });

    compileBtn.disabled = true;
    compileBtn.textContent = "Running...";

    try {
        const response = await fetch("/compile", {
            method: "POST",
            headers: {
                "Content-Type": "application/json"
            },
            body: JSON.stringify({ code: sourceCode })
        });

        const result = await response.json();

        if (!response.ok) {
            throw new Error(result.error || "Compilation failed.");
        }

        const output = result.output || "";

        const syntaxMarker =
            "========== SYNTAX AND SEMANTIC ANALYSIS ==========";

        const optimizationMarker =
            "========== CODE OPTIMIZATION ==========";

        const codegenMarker =
            "========== CODE GENERATION ==========";

        const lexicalSection = output.split(
            "========== LEXICAL ANALYSIS =========="
        )[1]?.split(syntaxMarker)[0] || "";

        const analysisSection = output.split(syntaxMarker)[1]
            ?.split(optimizationMarker)[0] || "";

        const optimizationSection = output.split(optimizationMarker)[1]
            ?.split(codegenMarker)[0] || "";

        const codegenSection = output.split(codegenMarker)[1] || "";

        // Lexical Analysis
        panels.lexical.textContent =
            lexicalSection.trim() || "No tokens found.";

        // Intermediate Code
        const intermediateLines = analysisSection
            .split("\n")
            .filter(line =>
                /^(t\d+|[a-zA-Z_]\w*) = .+$/.test(line.trim())
            );

        panels.intermediate.textContent =
            intermediateLines.length
                ? intermediateLines.join("\n")
                : "No intermediate code generated.";

        // Syntax Analysis
        const syntaxSuccess = analysisSection.includes(
            "Syntax and Semantic Analysis Successful!"
        );

        const syntaxError = analysisSection.includes("Syntax Error");

        if (syntaxError) {
            panels.syntax.textContent = analysisSection
                .split("\n")
                .filter(line =>
                    line.includes("Syntax Error") ||
                    line.includes("Starting Syntax Analysis")
                )
                .join("\n");
        } else if (syntaxSuccess) {
            panels.syntax.textContent =
                "Syntax Analysis Successful!\n\nProgram structure is valid.";
        } else {
            panels.syntax.textContent =
                "Syntax analysis could not be completed successfully.";
        }

        // Semantic Analysis
        const symbolTableStart = analysisSection.indexOf(
            "========== SYMBOL TABLE =========="
        );

        let semanticOutput = "";

        const semanticErrors = analysisSection
            .split("\n")
            .filter(line => line.includes("Semantic Error:"));

        if (semanticErrors.length > 0) {
            semanticOutput += semanticErrors.join("\n") + "\n\n";
        }

        if (symbolTableStart !== -1) {
            semanticOutput += analysisSection
                .substring(symbolTableStart)
                .trim();
        }

        if (!semanticErrors.length && syntaxSuccess) {
            semanticOutput =
                "Semantic Analysis Successful!\n\n" + semanticOutput;
        }

        panels.semantic.textContent =
            semanticOutput.trim() || "Semantic analysis could not be completed.";

        // Code Optimization
        panels.optimization.textContent =
            optimizationSection.trim() ||
            "Optimization not performed because an earlier phase failed.";

        // Code Generation
        panels.codegen.textContent =
            codegenSection.trim() ||
            "Code generation not performed because an earlier phase failed.";

    } catch (error) {
        Object.values(panels).forEach(panel => {
            panel.textContent = error.message;
        });
    } finally {
        compileBtn.disabled = false;
        compileBtn.textContent = "Run Code";
    }
});