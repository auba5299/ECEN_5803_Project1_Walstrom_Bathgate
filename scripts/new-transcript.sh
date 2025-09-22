#!/usr/bin/env bash
# Helper to create a new AI transcript file with standard header
# Usage: ./scripts/new-transcript.sh "tool" "short-title"
# Example: ./scripts/new-transcript.sh chatgpt add-template

set -euo pipefail
if [ "$#" -lt 2 ]; then
  echo "Usage: $0 <tool> <short-title> [submitter]"
  exit 1
fi
TOOL="$1"
TITLE="$2"
SUBMITTER="${3:-$(git config --get user.name || echo "") }"
DATE=$(date +%F)
DIR="$(dirname "$0")/../docs/ai-transcripts"
mkdir -p "$DIR"
FNAME="$DIR/${DATE}-${TOOL}-${TITLE}.md"
if [ -e "$FNAME" ]; then
  echo "File already exists: $FNAME"
  exit 1
fi
cat > "$FNAME" <<EOF
# AI Transcript: ${TITLE//-/ }

Date: $DATE
Tool: $TOOL

Submitted by: $SUBMITTER

Prompt (verbatim):


Response (verbatim):


Files changed:

How used:

Academic note:

EOF

echo "Created $FNAME"
chmod 644 "$FNAME"
