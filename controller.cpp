//
// Created by tau on 11/08/25.
//

#include "controller.h"

#include <fstream>
#include <nlohmann/json.hpp>
#include <optional>

const char* CONFIG_DIR_NAME = "qtotop";

Controller::Controller() {
    load();
}

Controller::~Controller() {
    save();
    tokenList.clear();
    //for (auto &token : tokenList) {
    //    remove token;
    //}
}

void Controller::add_token(std::string  name, std::string  account_name, TotopCrypt crypt, std::string key_base32,
             int interval, int digits) {
    last_id++;
    tokenList.emplace_back(last_id, std::move(name), std::move(account_name), crypt, std::move(key_base32), interval, digits);
}

void Controller::delete_token(long id) {
    for (auto it = tokenList.begin(); it != tokenList.end(); it++) {
        if (it.base()->id == id) {
            tokenList.erase(it);
            break;
        }
    }
}

void Controller::edit_token(long id, Token token) {
    for (auto it = tokenList.begin(); it != tokenList.end(); it++) {
        if (it->id == id) {
            it->name = token.name;
            it->accountName = token.accountName;
            it->crypt = token.crypt;
            it->set_key_base32(token.get_key_base32());
            it->interval = token.interval;
            it->digits = token.digits;
            it->last_code = 0;
            it->last_lap = 0;
            break;
        }
    }
}

std::optional<Token*> Controller::get_token(long id) {
    for (auto it = tokenList.begin(); it != tokenList.end(); it++) {
        if (it->id == id) {
            return it.base();
            break;
        }
    }

    return std::nullopt;
}

std::optional<std::string> get_save_path() {
    if (auto env = std::getenv("XDG_CONFIG_HOME")) {
        return std::string(env) + "/" + CONFIG_DIR_NAME;
    } else
    if (auto env = std::getenv("HOME")) {
        return std::string(env) + "/.config/" + CONFIG_DIR_NAME;
    } else
    if (auto env = std::getenv("appdata")) {
        return std::string(env) + "/Roaming/" + CONFIG_DIR_NAME;
    }

    return std::nullopt;
}

void Controller::load() {
    auto save_path = get_save_path();
    if (!save_path.has_value()) return;
    std::filesystem::create_directory(save_path.value());

    if (std::filesystem::exists(
        save_path.value() + "/tokens.json"
    )) {
        std::ifstream file(save_path.value() + "/tokens.json");

        nlohmann::json j;

        file >> j;

        for (auto& ser_token : j) {
           tokenList.emplace_back(
               ser_token["id"], ser_token["name"],
               ser_token["accountName"], ser_token["crypt"],
               ser_token["key_base32"],
               ser_token["interval"], ser_token["digits"]
           );

            last_id = std::max(last_id, static_cast<long>(ser_token["id"]));
        }

    };

}

void Controller::save() {
    auto save_path = get_save_path();
    if (!save_path.has_value()) return;

    nlohmann::json main;

    for (auto& token: tokenList) {
        nlohmann::json ser_token;
        ser_token["id"] = token.id;
        ser_token["name"] = token.name;
        ser_token["accountName"] = token.accountName;
        ser_token["key_base32"] = token.get_key_base32();
        ser_token["crypt"] = token.crypt;
        ser_token["interval"] = token.interval;
        ser_token["digits"] = token.digits;

        main.push_back(ser_token);
    }

    std::ofstream file(save_path.value() + "/tokens.json");

    file << main << std::endl;

    file.close();
}
