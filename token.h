//
// Created by tau on 11/08/25.
//

#ifndef TOKEN_H
#define TOKEN_H
#include <string>
#include <totop.h>


class Token {
    public:
    long id;
    std::string name;
    std::string accountName;
    TotopCrypt crypt = TOTOP_SHA1;
    unsigned char* key = nullptr;
    int keylength = 0;
    int interval = 0;
    int digits = 6;
    unsigned int last_code = 0;
    long last_lap = 0;

    private:
        std::string key_base32;

    public:
        Token(long id, std::string  name, std::string  account_name, TotopCrypt crypt, std::string key_base32,
            int interval, int digits);
        unsigned int get_code();
        int utime_to_refresh();
        ~Token();
        [[nodiscard]] std::string get_key_base32() const;
        void set_key_base32(const std::string& key_base32);
};



#endif //TOKEN_H
