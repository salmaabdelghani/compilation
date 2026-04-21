#!/bin/bash
# ============================================================
#  setup.sh — Install dependencies and launch the app
#  Run once:  chmod +x setup.sh && ./setup.sh
# ============================================================

set -e

echo "═══════════════════════════════════════"
echo "  SQL Interpreter — Setup Script"
echo "═══════════════════════════════════════"

# ── 1. System dependencies (Debian/Ubuntu) ──
echo ""
echo "[1/4] Installing system packages (flex, bison, gcc, python3-pip)..."
sudo apt-get update -qq
sudo apt-get install -y flex bison gcc make python3 python3-pip python3-venv

# ── 2. Python virtual environment ──
echo ""
echo "[2/4] Creating Python virtual environment..."
python3 -m venv venv
source venv/bin/activate
pip install --upgrade pip -q
pip install -r requirements.txt -q

# ── 3. Compile Flex/Bison ──
echo ""
echo "[3/4] Compiling the SQL parser..."
make

# ── 4. Launch Flask ──
echo ""
echo "[4/4] Starting Flask server..."
echo ""
echo "  ✓  Open your browser at:  http://localhost:5000"
echo ""
python app.py
