# Agent Instructions

This document provides essential guidelines for AI agents working on the **Cards** project.

## Core Mandates

1. **Reference ImGui Demo**: Before implementing any UI feature or widget, ALWAYS consult `imgui_demo.cpp` located in the `imgui-1.92.7/` directory. This file is the authoritative reference for high-quality ImGui implementation patterns, best practices, and available features.
2. **Project Identity**: Maintain the "Cards" project identity. This is a modern Mac application (with cross-platform potential) focused on card-based interactions or management.
3. **C++ Excellence**:
   - Follow modern C++ best practices (C++20/23).
   - Keep the codebase clean, modular, and well-documented.
   - Prefer RAII and standard library features where appropriate.
4. **Consistency**: Ensure new code aligns with the existing architectural patterns defined in `Vault/10_Architecture/App_Structure.md`.

## Workflow

- **Context Awareness**: Always read the relevant documentation in this Vault before starting a task.
- **Documentation**: Update the Vault when introducing new architectural patterns or significant features.
- **Incremental Progress**: Break down complex tasks into smaller, verifiable steps.
