# Source prompts

The following verbatim prompt (from `docs/ai-transcripts/2025-09-22-chatgpt-add-template.md`) was used to generate this instruction file:

"Help me add a logging template to COMMAND_TRACKING.md that tracks AI prompts and responses for academic submission."

See the full transcript at: `docs/ai-transcripts/2025-09-22-chatgpt-add-template.md`

# AI Usage & Transcript Instructions

//This is GPT-5 mini generated.  

This short guide explains the minimal workflow to satisfy the course requirement to save AI prompts and responses when they are used for project work (Module 1, Module 2, etc.). Save transcripts in `docs/ai-transcripts/` and reference them from `COMMAND_TRACKING.md`.

1) Create a transcript (recommended)

Use the helper script to create a dated transcript file skeleton.

```bash
./scripts/new-transcript.sh <tool> <short-title> [submitter]
# Example:
./scripts/new-transcript.sh chatgpt explain-sqrt
```

The created file will be: `docs/ai-transcripts/YYYY-MM-DD-<tool>-<short-title>.md`.

2) Paste verbatim prompt + response

Open the created file and paste the exact prompt you typed under "Prompt (verbatim):" and the exact reply under "Response (verbatim):". Fill "Files changed" and "How used".

3) Stage and commit together with code changes

When the AI output affected important project work (a Module), stage the transcript with the code changes and commit:

```bash
git add docs/ai-transcripts/YYYY-MM-DD-<tool>-<title>.md COMMAND_TRACKING.md <modified-files>
git commit -m "Module 1: short summary of change"
git push origin main
```

4) Install the local git hooks (optional but recommended)

The repository includes a small hook installer and a pre-commit hook that warns when you commit module-related code without a staged transcript. Install it once per machine:

```bash
chmod +x scripts/install-git-hooks.sh
./scripts/install-git-hooks.sh
```

If you get a "permission denied" when running the installer, run the `chmod` line first (shown above).

5) (Optional) Enforce strict checking

To make the pre-commit hook block commits until a transcript is staged, enable strict mode in your shell:

```bash
export STRICT_AI_TRACKING=1
# add that line to ~/.zshrc to persist
```

6) What to include and what not to include
- Include: verbatim prompt, verbatim response (if instructor requires), which files were changed, and a short note describing how the AI output was used.
- Do NOT include: API keys, passwords, or any sensitive/private data. Redact before saving and note that you redacted the content.

7) If you cannot reconstruct old prompts

If you already used AI extensively earlier and cannot reconstruct every prompt, add a short "Retrospective" entry in `COMMAND_TRACKING.md` that briefly documents:

- The date you set up this tracking workflow
- Major AI-assisted actions you remember (e.g., "Used AI to design sqrt approximation algorithm for Module 1")
- Which transcripts are available and which cannot be reconstructed

8) Packaging transcripts for submission

When you hand in a module, you can either point the grader to the repo URL+commit hash or create a submission bundle. A simple bundle is a zip of `docs/ai-transcripts/` and `COMMAND_TRACKING.md`.

```bash
zip -r submission-transcripts.zip docs/ai-transcripts COMMAND_TRACKING.md
```

If you want, we can add a small script that automates indexing and packaging.

Questions or changes
- If you'd like the helper script to prompt for the submitter name or auto-fill from `git config`, that's already implemented; pass the submitter as the third argument to `new-transcript.sh` to override.
- If you'd like stricter enforcement, I can adjust the hooks to block by default or require module-tagged commit messages to include transcripts.

---

Saved-by: Audrey Walstrom (AI-tracking helper)
