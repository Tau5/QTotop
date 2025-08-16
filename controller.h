//
// Created by tau on 11/08/25.
//

#ifndef CONTROLLER_H
#define CONTROLLER_H
#include <optional>
#include <vector>

#include "token.h"


class Controller {
    long last_id = -1;

    public:
        std::vector<Token> tokenList;
        Controller();
        ~Controller();

        void add_token(std::string name, std::string account_name, TotopCrypt crypt, std::string key_base32,
                       int interval, int digits);
        void delete_token(long id);
        void edit_token(long id, Token token);
        std::optional<Token*> get_token(long id);

        void load();
        void save();
};


#endif //CONTROLLER_H
