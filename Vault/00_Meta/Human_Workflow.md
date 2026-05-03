# Human Workflow

This document outlines how the human developer interacts with the **Cards** Knowledge Vault and the AI agents.

## The Vault as a Foundation

The `Vault/` directory serves as the "Knowledge Foundation" for the project. It is designed to be Obsidian-compatible for easy navigation and visualization.

- **Source of Truth**: All architectural decisions, feature specifications, and tech stack details should be documented here.
- **Agent Grounding**: AI agents use these documents to understand the project's context and constraints.

## Guidelines

1. **Feature Descriptions**: When planning a new feature, create a detailed markdown file in `Vault/20_Features/`. Include:
   - User stories or goals.
   - UI/UX requirements.
   - Technical considerations.
2. **Architecture Updates**: If the project structure or core dependencies change, update `Vault/10_Architecture/App_Structure.md`.
3. **Tech Stack Tracking**: Document specific libraries, versions, and configurations in `Vault/30_Tech_Stack/`.

## Collaboration with Agents

- Use the Vault to provide high-level instructions and context.
- Review agent-generated code against the standards set in `Agent_Instructions.md`.
