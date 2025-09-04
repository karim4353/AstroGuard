# Contributing to AstroGuard

Thank you for your interest in contributing to AstroGuard! We welcome contributions from the community to improve this adaptive fault-tolerant autonomous navigation firmware project. Please follow these guidelines to ensure a smooth collaboration process.

## Getting Started
1. **Fork the Repository**: Click the "Fork" button on the project's GitHub page to create your own copy.
2. **Clone Your Fork**: `git clone https://github.com/<your-username>/AstroGuard.git`
3. **Set Up the Environment**: Follow the instructions in `docs/setup.md` to install dependencies and configure your development environment.
4. **Create a Branch**: Use a descriptive branch name, e.g., `git checkout -b feature/add-new-sensor-driver`

## Contribution Workflow
1. **Make Changes**: Implement your feature, fix a bug, or update documentation. Ensure your code follows the project's style (e.g., use clang-format for C/C++ code).
2. **Test Your Changes**: Run unit tests (e.g., `scripts/test.sh`) and verify firmware on hardware or in simulation (e.g., using MATLAB/Simulink models).
3. **Commit Changes**: Write clear commit messages, e.g., `git commit -m "Add context-aware adjustments to trajectory planning"`
4. **Push to Your Fork**: `git push origin <your-branch>`
5. **Open a Pull Request**: Submit a PR to the main repository with a detailed description of your changes, including any relevant issues fixed or features added.

## Code Standards
- **Language**: C/C++ for firmware, Python for ML, MATLAB for simulation.
- **Style**: Follow Google C++ Style Guide; use 4-space indentation.
- **Testing**: Add unit tests for new features (e.g., in `firmware/tests/`).
- **Documentation**: Update `docs/architecture.md` or relevant files for architectural changes.

## Issue Reporting
- Report bugs or suggest features via GitHub Issues.
- Provide detailed steps to reproduce, expected vs. actual behavior, and environment details.

## Code of Conduct
- Be respectful and inclusive.
- Follow the Contributor Covenant Code of Conduct.

## License
Contributions are licensed under the project's MIT License (see `LICENSE`).

For questions, contact the maintainers via GitHub Issues.

Happy contributing!