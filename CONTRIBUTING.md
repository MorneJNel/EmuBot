# Contributing

## Workflow

1. Fork the repo on GitHub.
2. Clone your fork locally.
3. Create a branch: `git checkout -b feature/your_node_name`
4. Build your node in `src/your_node/`.
5. Document it in `docs/nodes/your_node.md`.
6. Open a Pull Request to `main` when ready.

## Rules

- Never push directly to `main`.
- Always sync before starting new work:
  ```bash
  git fetch upstream && git merge upstream/main
  ```
- All topic names, message types, and frequencies are defined in `docs/ros2_architecture.md` — do not change them without approval from the repo admin.
