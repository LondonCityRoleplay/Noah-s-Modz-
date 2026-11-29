
# Noah's Modz — Build Information

## Project Target
- Platform: PlayStation 4
- Firmware: 14.02
- Game: Grand Theft Auto V
- Game version: 1.57
- Title ID: CUSA00411
- Environment: GoldHEN
- Mode: Story Mode Only

## Build Environment

The project requires:
- OpenOrbis PS4 Toolchain
- Compatible LLVM compiler
- GoldHEN Plugins SDK
- PS4-compatible linker configuration

## Build Validation

A successful standard Linux CMake build only validates the portable C++ components.

It does not validate:
- PS4 PRX compilation
- Plugin loading
- GoldHEN compatibility
- GTA V compatibility

## Testing Status

PS4 compilation and console testing have not yet been verified.
