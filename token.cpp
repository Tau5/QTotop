//
// Created by tau on 11/08/25.
//

#include "token.h"

#include <ctime>
#include <stdlib.h>
#include <utility>

std::string Token::get_key_base32() const {
    return key_base32;
}

void Token::set_key_base32(const std::string& key_base32) {
    this->key_base32 = key_base32;

    int len = this->key_base32.length();

    this->key = Totop_decode_base32(this->key_base32.c_str(), len, &keylength);

}

Token::Token(long id, std::string  name, std::string  account_name, TotopCrypt crypt, std::string key_base32,
             int interval, int digits)
    : id(id),
      name(std::move(name)),
      accountName(std::move(account_name)),
      crypt(crypt),
      key_base32(std::move(key_base32)),
      interval(interval),
      digits(digits)
    {

    int len = this->key_base32.length();

    this->key = Totop_decode_base32(this->key_base32.c_str(), len, &keylength);

}

unsigned int Token::get_code() {
    time_t utime = time(NULL);
    long lap = (int) (utime / this->interval);
    if (lap > last_lap) {
        unsigned int counter = Totop_topt_get_counter(interval);
        last_code = Totop_get_code(
                crypt,
                key,
                keylength,
                counter,
                digits
            );
        last_lap = lap;
    }

    return last_code;
}

// 0-100 remaining time in percentage, for use in display
int Token::utime_to_refresh() {
   time_t utime = time(NULL);
    // return utime % interval / (float) interval;
   return utime + (interval - (utime % interval));
}

Token::~Token() {
    //free(this->key);
}


