#include <libreborn/log.h>
#include <libreborn/util/util.h>
#include <libreborn/util/string.h>
#include <symbols/Minecraft.h>
#include <symbols/LocalPlayer.h>
#include <symbols/Entity.h>
#include <symbols/Inventory.h>
#include <symbols/ItemInstance.h>
#include <symbols/Gui.h>
#include <symbols/ChatPacket.h>
#include <mods/chat/chat.h>
#include <string>
#include <sstream>
#include <vector>

static std::vector<std::string> split_string(const std::string &str) {
    std::vector<std::string> parts;
    std::istringstream stream(str);
    std::string part;
    while (stream >> part) {
        parts.push_back(part);
    }
    return parts;
}

static void send_message(Minecraft *mc, const std::string &msg) {
    Gui *gui = &mc->gui;
    gui->addMessage(to_cp437(msg));
}

static std::string handle_command(Minecraft *mc, const std::string &cmd) {
    if (!mc->player) {
        return "No player available";
    }
    std::vector<std::string> parts = split_string(cmd);
    if (parts.empty()) {
        return "";
    }
    std::string command = parts[0];

    if (command == "give" && parts.size() >= 2) {
        int id = std::stoi(parts[1]);
        int count = parts.size() >= 3 ? std::stoi(parts[2]) : 1;
        int aux = parts.size() >= 4 ? std::stoi(parts[3]) : 0;
        ItemInstance item;
        item.count = count;
        item.id = id;
        item.auxiliary = aux;
        mc->player->inventory->addItem(&item);
        return "Given " + std::to_string(count) + "x item " + std::to_string(id) + ":" + std::to_string(aux);
    }

    if (command == "gmc" || command == "creative") {
        mc->setIsCreativeMode(true);
        return "Game mode set to Creative";
    }

    if (command == "gms" || command == "survival") {
        mc->setIsCreativeMode(false);
        return "Game mode set to Survival";
    }

    if (command == "fly") {
        unsigned char *abilities = (unsigned char *) &mc->player->abilities;
        bool flying = abilities[2];
        abilities[1] = !flying;
        abilities[2] = !flying;
        return flying ? "Flight disabled" : "Flight enabled";
    }

    if (command == "noclip") {
        unsigned char *entity = (unsigned char *) (Entity *) mc->player;
        bool noclip = entity[0xb1];
        entity[0xb1] = !noclip;
        return noclip ? "Noclip disabled" : "Noclip enabled";
    }

    return "Unknown command: " + command;
}

HOOK(chat_handle_packet_send, void, (const Minecraft *minecraft, ChatPacket *packet)) {
    std::string message = packet->message;
    if (!message.empty() && message[0] == '!') {
        message = from_cp437(message);
        message = message.substr(1);
        Minecraft *mc = (Minecraft *) minecraft;
        std::string result = handle_command(mc, message);
        if (!result.empty()) {
            send_message(mc, result);
        }
    } else {
        real_chat_handle_packet_send()(minecraft, packet);
    }
}

__attribute__((constructor)) static void init() {
    INFO("Loading Admin Mod!");
}
