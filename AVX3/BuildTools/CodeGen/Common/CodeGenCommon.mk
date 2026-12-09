# Shared code-generation make helpers.
# These avoid POSIX shell commands so code generation can run under native Windows make.

# This is the folder containing this Makefile, which is used to find the Python scripts
# that implement the shell command replacements below.
CODEGEN_COMMON_DIR := $(dir $(lastword $(MAKEFILE_LIST)))

# Python script that implements the shell command replacements below.
SHELL_COMMAND_HELPERS ?= $(CODEGEN_COMMON_DIR)ShellCommandHelpers.py

# Replacement for the shell command mkdir -p <path>.
MKDIR_P = $(PYTHON) $(SHELL_COMMAND_HELPERS) mkdir-p "$(1)"

# Replacement for the shell command rm -rf <paths>, including glob expansion.
RM_RF = $(PYTHON) $(SHELL_COMMAND_HELPERS) rm-rf "$(1)"

# Replacement for the shell command touch <file>.
TOUCH = $(PYTHON) $(SHELL_COMMAND_HELPERS) touch "$(1)"

# Make-only helper to convert space-separated items to comma-separated.
# Replacement for shell pipelines like:
#   echo $(TYPESXMLFILES) | sed 's/ /,/g'
# Use as: $(call SPACE_TO_COMMA,$(TYPESXMLFILES))
empty :=
space := $(empty) $(empty)
comma := ,
SPACE_TO_COMMA = $(subst $(space),$(comma),$(strip $(1)))
