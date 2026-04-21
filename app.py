# ============================================================
#  app.py — Flask API for the SQL Interpreter
#  Run:  python app.py
#  API : POST /api/analyze  (JSON query or file upload)
#        POST /api/build     (recompile the binary)
# ============================================================

import os
import subprocess
import tempfile
import re
from flask import Flask, request, jsonify, render_template

app = Flask(__name__)

# ── Path to the compiled binary (same directory as app.py) ──
BASE_DIR    = os.path.dirname(os.path.abspath(__file__))
BINARY      = os.path.join(BASE_DIR, "sql_parser")
MAKEFILE    = os.path.join(BASE_DIR, "Makefile")
MAX_SIZE_MB = 2


# ─────────────────────────────────────────────────────────────
#  Helpers
# ─────────────────────────────────────────────────────────────

def binary_exists():
    return os.path.isfile(BINARY) and os.access(BINARY, os.X_OK)


def run_parser(filepath: str) -> dict:
    """Run the sql_parser binary on *filepath* and return parsed output."""
    if not binary_exists():
        return {
            "success": False,
            "error": "Le binaire sql_parser n'existe pas. Cliquez sur 'Compiler' d'abord.",
            "lines": [],
            "stats": {}
        }

    try:
        result = subprocess.run(
            [BINARY, filepath],
            capture_output=True,
            text=True,
            timeout=15,
            cwd=BASE_DIR
        )
        stdout = result.stdout
        stderr = result.stderr

        lines = parse_output(stdout, stderr)
        stats = extract_stats(stdout)

        return {
            "success": True,
            "raw_stdout": stdout,
            "raw_stderr": stderr,
            "lines": lines,
            "stats": stats
        }

    except subprocess.TimeoutExpired:
        return {"success": False, "error": "Timeout: l'analyse a pris trop de temps.", "lines": [], "stats": {}}
    except Exception as e:
        return {"success": False, "error": str(e), "lines": [], "stats": {}}


def parse_output(stdout: str, stderr: str) -> list:
    """Convert raw stdout/stderr into structured line objects."""
    lines = []

    for line in stderr.splitlines():
        line = line.strip()
        if not line:
            continue
        if "[ERREUR LEXICALE]" in line:
            lines.append({"type": "error_lex",   "text": line})
        elif "[ERREUR SYNTAXIQUE]" in line:
            lines.append({"type": "error_syn",   "text": line})
        elif "[ERREUR SEMANTIQUE]" in line:
            lines.append({"type": "error_sem",   "text": line})
        else:
            lines.append({"type": "error_other", "text": line})

    for line in stdout.splitlines():
        s = line.strip()
        if not s:
            continue
        if s.startswith("==="):
            lines.append({"type": "header",    "text": s})
        elif "[OK]" in s:
            lines.append({"type": "ok",        "text": s})
        elif "[ERREUR" in s:
            lines.append({"type": "error_syn", "text": s})
        elif any(s.startswith(k) for k in ("SELECT", "UPDATE", "DELETE", "Requetes")):
            lines.append({"type": "stat",      "text": s})
        elif set(s) == {"-"}:
            lines.append({"type": "separator", "text": s})
        else:
            lines.append({"type": "info",      "text": s})

    return lines


def extract_stats(stdout: str) -> dict:
    """Extract numeric statistics from the rapport section."""
    stats = {}
    patterns = {
        "select": r"SELECT\s*:\s*(\d+)",
        "update": r"UPDATE\s*:\s*(\d+)",
        "delete": r"DELETE\s*:\s*(\d+)",
        "where":  r"Requetes avec WHERE\s*:\s*(\d+)",
    }
    for key, pat in patterns.items():
        m = re.search(pat, stdout)
        stats[key] = int(m.group(1)) if m else 0
    return stats


def build_binary() -> dict:
    """Run make to (re)compile the binary."""
    if not os.path.isfile(MAKEFILE):
        return {"success": False, "error": "Makefile introuvable dans le répertoire du projet."}
    try:
        result = subprocess.run(
            ["make", "-C", BASE_DIR],
            capture_output=True, text=True, timeout=60
        )
        if result.returncode == 0:
            return {"success": True, "output": result.stdout + result.stderr}
        else:
            return {"success": False, "error": result.stderr or result.stdout}
    except FileNotFoundError:
        return {"success": False, "error": "Commande 'make' introuvable. Installez make, flex, bison et gcc."}
    except Exception as e:
        return {"success": False, "error": str(e)}


# ─────────────────────────────────────────────────────────────
#  Routes
# ─────────────────────────────────────────────────────────────

@app.route("/")
def index():
    return render_template("index.html")


@app.route("/api/status")
def status():
    return jsonify({
        "binary_ready": binary_exists(),
        "binary_path":  BINARY
    })


@app.route("/api/analyze", methods=["POST"])
def analyze():
    tmp_path = None
    try:
        if request.is_json:
            data  = request.get_json()
            query = data.get("query", "").strip()
            if not query:
                return jsonify({"success": False, "error": "Requête vide."}), 400
            with tempfile.NamedTemporaryFile(
                mode="w", suffix=".sql", delete=False, dir=BASE_DIR
            ) as tmp:
                tmp.write(query)
                tmp_path = tmp.name

        elif "file" in request.files:
            f = request.files["file"]
            if f.filename == "":
                return jsonify({"success": False, "error": "Aucun fichier sélectionné."}), 400
            with tempfile.NamedTemporaryFile(
                mode="wb", suffix=".sql", delete=False, dir=BASE_DIR
            ) as tmp:
                f.save(tmp)
                tmp_path = tmp.name
        else:
            return jsonify({"success": False, "error": "Données manquantes (query ou fichier)."}), 400

        result = run_parser(tmp_path)
        return jsonify(result)

    finally:
        if tmp_path and os.path.exists(tmp_path):
            os.remove(tmp_path)


@app.route("/api/build", methods=["POST"])
def build():
    result = build_binary()
    return jsonify(result), (200 if result["success"] else 500)


# ─────────────────────────────────────────────────────────────
if __name__ == "__main__":
    app.run(debug=True, host="0.0.0.0", port=5000)