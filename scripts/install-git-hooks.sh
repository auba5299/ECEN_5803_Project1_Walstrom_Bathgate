#!/usr/bin/env bash
# Install git hooks from .githooks/ into .git/hooks/
set -euo pipefail
ROOT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
HOOKS_DIR="$ROOT_DIR/.githooks"
GIT_HOOKS_DIR="$ROOT_DIR/.git/hooks"

if [ ! -d "$GIT_HOOKS_DIR" ]; then
  echo "No .git/hooks directory found. Are you inside a git repo?"
  exit 1
fi

for hook in "$HOOKS_DIR"/*; do
  hook_name=$(basename "$hook")
  target="$GIT_HOOKS_DIR/$hook_name"
  echo "Installing $hook_name -> $target"
  cp "$hook" "$target"
  chmod +x "$target"
done

echo "Git hooks installed. To enable strict blocking behavior set: export STRICT_AI_TRACKING=1"
