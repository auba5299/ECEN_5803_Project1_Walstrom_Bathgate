# ECEN 5803 Project 1 - Command Tracking Log
**Student:** Audrey Walstrom & Bathgate  
**Date Started:** September 22, 2025  
**Project:** STM32F401 Embedded Systems Assembly Lab  

---

Submitted by: Audrey Walstrom

---

## Repository Management Commands

### Initial Setup & Structure Fix
```bash
# Check current directory structure
ls -la

# Examine nested directory issue
ls -la ECEN_5803_Project1_Walstrom_Bathgate/

# Compare file timestamps between root and nested directories
ls -la main.c ECEN_5803_Project1_Walstrom_Bathgate/main.c

# Fix nested directory structure using rsync (preserve newer files)
rsync -av --exclude='.git' "ECEN_5803_Project1_Walstrom_Bathgate/" . --backup --backup-dir=backup_nested

# Remove the problematic nested directory
rm -rf "ECEN_5803_Project1_Walstrom_Bathgate"

# Clean up backup files
rm -rf backup_nested
```

### Git Repository Cleanup
```bash
# Check git status before cleanup
git status

# Stage all changes including deletions
git add -A

# Check what's staged for commit
git status

# Commit the structural fixes
git commit -m "Fix nested directory structure - remove duplicate ECEN_5803_Project1_Walstrom_Bathgate folder"

# Push changes to GitHub
git push origin main

# Verify clean state
git status
```

---

## Build & Development Commands

### Project Build Commands
```bash
# Module 1: String Processing and Square Root Approximation
# Build current project
cbuild AsmLab.cproject.yml

# Clean build artifacts
rm -rf Objects/ out/ tmp/

# Build using cmake (if STMCubeIDE)
cmake --build tmp/

# Check build outputs
ls -la Objects/
ls -la out/

# Module 1 started: September 22, 2025
# Working on assembly vs C comparison and sqrt approximation
```

### Debugging & Flash Commands
```bash
# TODO: Add debugging commands as you use them
# Examples might include:
# openocd -f board/st_nucleo_f4.cfg
# arm-none-eabi-gdb
# st-flash write AsmLab.bin 0x8000000
```

---

## File Operations & Analysis

### Code Analysis
```bash
# TODO: Add commands for code analysis
# Examples might include:
# grep -r "function_name" drivers/
# find . -name "*.c" -exec grep -l "pattern" {} \;
# objdump -d Objects/main.o
```

### File Management
```bash
# List project structure
find . -type f -name "*.c" -o -name "*.h" | head -20

# Check file sizes
ls -lah Objects/
ls -lah out/
```

---

## Hardware Interface Commands

### Serial Communication
```bash
# TODO: Add serial commands as you use them
# Examples might include:
# screen /dev/tty.usbmodem* 115200
# minicom -D /dev/ttyACM0 -b 115200
# picocom /dev/ttyUSB0 -b 115200
```

### Hardware Discovery
```bash
# TODO: Add hardware detection commands
# Examples might include:
# lsusb (Linux) or system_profiler SPUSBDataType (macOS)
# ls /dev/tty*
# dmesg | grep -i usb
```

---

## Documentation & Analysis Commands

### Code Documentation
```bash
# Generate file tree for documentation
tree -I 'Objects|tmp|out|.git' --dirsfirst

# Count lines of code
find . -name "*.c" -o -name "*.h" | xargs wc -l

# Find TODO comments
grep -r "TODO\|FIXME\|HACK" --include="*.c" --include="*.h" .
```

### Project Statistics
```bash
# Show commit history
git log --oneline -10

# Show project file counts
find . -name "*.c" | wc -l
find . -name "*.h" | wc -l
find . -name "*.s" | wc -l
```

---

## Troubleshooting Commands

### Permission & Access Issues
```bash
# TODO: Add troubleshooting commands as needed
# Examples might include:
# sudo chmod 666 /dev/ttyACM0
# sudo usermod -a -G dialout $USER
```

### Build Issues
```bash
# TODO: Add build troubleshooting commands
# Examples might include:
# make clean && make
# rm -rf tmp/ && cbuild
```

---

## Module 1: Assembly vs C Programming (Sept 22, 2025)

### Current Status: In Progress
- ✅ Repository structure cleaned up
- ✅ String processing assembly functions implemented
- 🔄 Working on square root approximation algorithm
- ⏳ Need to implement C versions for comparison
- ⏳ Need to analyze memory usage differences

### Module 1 Commands Used
```bash
# Examine current main.c implementation
cat main.c

# Check project structure for drivers
ls -la drivers/

# Look at existing assembly functions
grep -A 10 "__attribute__((naked))" main.c

# Add command tracking document to repository
git add COMMAND_TRACKING.md
git status
git commit -m "Add comprehensive command tracking document for Module 1"
git push origin main

# TODO: Implement sqrt approximation
# TODO: Create C versions of string functions
# TODO: Compare memory usage (.map file analysis)
```

### Module 1 Technical Notes
- Assembly functions use naked attribute to avoid compiler prologue/epilogue
- String copy function uses LDRB/STRB for byte operations
- Capitalize function converts lowercase to uppercase (ASCII manipulation)
- Need to implement bisection method for square root approximation

---

## Notes & Observations

### Command Learning Points
- **rsync**: Powerful tool for syncing directories while preserving file attributes and creating backups
- **git add -A**: Stages all changes including deletions, better than `git add .` for structural changes
- **tree command**: Excellent for visualizing project structure in documentation
- **find with multiple file types**: Using `-name "*.c" -o -name "*.h"` for multiple extensions

### Project-Specific Insights
- Initial project had nested directory structure that needed cleanup
- Build system uses cbuild/cmake combination
- Multiple output directories: Objects/, out/, tmp/
- Clangd integration for IDE support

### Issues Resolved
1. **Nested Directory Structure** (Sept 22, 2025)
   - Problem: Duplicate project folder inside itself
   - Solution: Used rsync to merge content, then removed nested structure
   - Commands: `rsync -av --exclude='.git'` followed by `rm -rf`

---

## Command Reference Quick Guide

### Most Used Commands
```bash
git status              # Check repository state
git add -A             # Stage all changes
git commit -m "msg"    # Commit with message
git push origin main   # Push to remote
ls -la                 # List files with details
find . -name "pattern" # Find files by pattern
```

### Emergency Commands
```bash
git restore --staged .  # Unstage all files
git restore .          # Discard all changes
git reset --hard HEAD  # Reset to last commit (DANGER!)
```

---

**Last Updated:** September 22, 2025  
**Next Update:** [Add date when you add more commands]

---

*Note: This document will be updated throughout the project as new commands are used. Each significant command or workflow will be documented with context and purpose.*

---

## AI / External Assistance Log

Purpose: track interactions with AI systems (ChatGPT, Claude, Copilot), online forums, or other external helpers used to complete the project. Record prompts verbatim when required by the instructor and include a short summary of how the suggestion was used.

Template for each entry:

```markdown
- Date: YYYY-MM-DD
- Tool: (e.g., ChatGPT / Claude / StackOverflow)
- Prompt (verbatim):
   > "...paste full prompt here..."
- Response (short summary or verbatim if required):
   > "...paste key response or link to full transcript file..."
- Files changed: list of files modified as a result (e.g., main.c, drivers/adc.c)
- How used: brief notes on which parts of the response were used verbatim and which were adapted
- Academic note: whether instructor permission is required / citation included
```

Example entry (short form):

```markdown
- Date: 2025-09-22
- Tool: ChatGPT (OpenAI)
- Prompt (verbatim):
   > "Help me add a logging template to COMMAND_TRACKING.md that tracks AI prompts and responses for academic submission."
- Response (short summary):
   > Suggested an "AI / External Assistance Log" section with a template and example entry. Recommended storing full transcripts under docs/ai-transcripts/.
- Files changed: COMMAND_TRACKING.md
- How used: Template added verbatim; will store full transcripts in docs/ai-transcripts/ when available.
- Academic note: Instructor requires verbatim prompts and responses for any AI-assisted work; saved transcript as docs/ai-transcripts/2025-09-22-chatgpt-add-template.md
```

Where to store full transcripts
- Create a folder `docs/ai-transcripts/` at the repository root. Save full prompt+response pairs there as .md files named with date and tool (example: `2025-09-22-chatgpt-add-template.md`).

Minimal guidance for use
- Always paste the full prompt and full response if the instructor specifically requests verbatim content.
- Otherwise include a verbatim prompt, a short summary of the response, and a clear note about what was copied verbatim vs adapted.
- Cite the tool and date in your submission (e.g., "AI assistance: ChatGPT, 2025-09-22").

Required checklist for each AI transcript
- [ ] Verbatim prompt saved in `docs/ai-transcripts/` (full text of what you typed to the AI)
- [ ] Verbatim response saved in `docs/ai-transcripts/` (full text from the AI) or note that response is summarized if instructor allows
- [ ] File named: `YYYY-MM-DD-<tool>-<short-title>.md` (e.g., `2025-09-22-chatgpt-add-template.md`)
- [ ] Files changed list and short explanation of how the AI output was used
- [ ] Academic note: permission/citation statement if required by instructor

Mandatory policy note
- If your instructor requires verbatim prompts and responses, save both in `docs/ai-transcripts/` and reference the transcript file in `COMMAND_TRACKING.md`. Failure to include verbatim prompts when requested may violate course policy.

# AI Assistance Transcript  
**Date:** 2025-09-25  
**Tool:** ChatGPT (OpenAI)  
**Context:** ECEN 5803 Project 1 — Module 1 StringC integration, debugging in VS Code with Keil CMSIS packs  

---

## Prompt & Response Highlights

### Prompt 1
> "i have the nucleo here. should i test with board"

**Response (summary):**  
Advised confirming build success in VS Code before flashing to the Nucleo board. Suggested testing on hardware once compilation succeeds to validate semihosting/debugger configuration.  

---

### Prompt 2
> "wait...is it stopping at main? ... Waiting for execution to stop at: main"

**Response (summary):**  
Explained that the CMSIS/Keil debugger is configured to auto-break at `main()` by default, which is expected. Clarified that this does not mean a runtime crash — execution halts at main to allow inspection.  

---

### Prompt 3
> "i need to revert changes I made in VS code"

**Response (summary):**  
Walked through Git recovery options:  
- Use `git log` to identify last good commit  
- Use `git reset --hard <commit>` to reset  
- Use `git checkout -- <file>` to restore specific files  

---

### Prompt 4
> "ok. i'm back to this ... semihosting enabled automatically ... please help solve the semihosting issue"

**Response (summary):**  
Explained semihosting auto-enables when `printf`/I/O stubs are detected. Suggested either:  
- Retargeting I/O (e.g., `retarget_nosemihost.c` with `fputc`)  
- Or disabling semihosting in the `.dbgconf` file.  
Goal: avoid hangs due to missing semihosting handler.  

---

### Prompt 5
> "Error: L6200E: Symbol my_strcpy multiply defined (by string_c.o and main.o)."

**Response (summary):**  
Clarified that the error occurred because assembly versions of `my_strcpy`/`my_capitalize` were defined in both `main.c` and `string_c.c`. Recommended keeping them only in `string_c.c` and declaring them in `string_c.h` for use in `main.c`.  

---

### Prompt 6
> "can you turn this assembly code into c: ..."

**Response (summary):**  
Translated `my_strcpy` and `my_capitalize` from ARM assembly to equivalent C implementations, preserving logic:
- `my_strcpy`: manual loop copying bytes until `\0`.  

