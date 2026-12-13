from flask import Flask, request, jsonify, send_from_directory
import subprocess
import os

app = Flask(__name__, static_folder="../frontend", static_url_path="")

PROJECT_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
COMPILER_DIR = os.path.join(PROJECT_DIR, "compiler")
COMPILER_EXE = os.path.join(COMPILER_DIR, "compilex.exe")
INPUT_FILE = os.path.join(COMPILER_DIR, "input.c")


@app.route("/")
def home():
    return send_from_directory(app.static_folder, "index.html")


@app.route("/compile", methods=["POST"])
def compile_code():
    data = request.get_json(silent=True) or {}
    source_code = data.get("code", "")

    if not source_code.strip():
        return jsonify({"error": "No source code provided"}), 400

    if not os.path.exists(COMPILER_EXE):
        return jsonify({"error": "Compiler executable not found"}), 500

    try:
        with open(INPUT_FILE, "w") as file:
            file.write(source_code)

        result = subprocess.run(
            [COMPILER_EXE],
            cwd=COMPILER_DIR,
            capture_output=True,
            text=True,
            timeout=10
        )

        output = result.stdout + result.stderr

        return jsonify({
            "output": output,
            "success": result.returncode == 0
        })

    except subprocess.TimeoutExpired:
        return jsonify({"error": "Compilation timed out"}), 500

    except Exception as e:
        return jsonify({"error": str(e)}), 500


if __name__ == "__main__":
    app.run(debug=True)