# Admin Mod for Minecraft Pi Edition Reborn

A mod that adds admin commands via in-game chat for Minecraft Pi Edition Reborn.

## Commands

All commands are prefixed with `!` and typed directly in the in-game chat.

| Command | Description |
|---|---|
| `!give <id> [count] [data]` | Give yourself an item. Example: `!give 1 64` gives 64 stone |
| `!gmc` / `!creative` | Switch to Creative mode |
| `!gms` / `!survival` | Switch to Survival mode |
| `!fly` | Toggle flight on/off |
| `!noclip` | Toggle noclip on/off (walk through blocks) |

## How It Works

The mod hooks into `chat_handle_packet_send` using the `HOOK` macro from the MCPI-Reborn SDK. When a chat message starts with `!`, the mod intercepts it, parses the command, and performs the requested action directly on the game state — the message is never broadcast to other players.

### Technical details

- **Give items**: Creates an `ItemInstance` struct and adds it to the player's `Inventory` via `FillingContainer::addItem`.
- **Creative/Survival mode**: Calls `Minecraft::setIsCreativeMode()` to toggle the game mode.
- **Flight**: Modifies the player's `Abilities` struct (sets `mayFly` and `flying` flags at raw offsets).
- **Noclip**: Sets the `noPhysics` flag on the player's `Entity` (raw byte at offset 0xB1).

## Building from source

```sh
cd admin-mod
./build.sh
```

This generates `build/libadmin-mod.so`.

## Installation

1. Build or download `libadmin-mod.so`
2. Copy it to your MCPI-Reborn mods folder:
   ```sh
   cp build/libadmin-mod.so ~/.minecraft-pi/mods/
   ```
3. Launch Minecraft Pi Edition Reborn

## Requirements

- Minecraft Pi Edition Reborn installed and run at least once (to generate the SDK)
- CMake
- ARM cross-compiler: `g++-arm-linux-gnueabihf`
- Make or Ninja
