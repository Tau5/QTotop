# QTotop

This is a simple TOTP application made in QT6 using [Totop](https://github.com/Tau5/Totop), my C TOTP library

TOTP is the standard for 2-Factor Authentication used by apps like Google Authenticator or Authy

## Compiling

### Dependencies

- QT6
- nlohmann_json

### Compile instructions

First install dependencies (See above)

```shell
git clone --recurse-submodules https://github.com/Tau5/qtotop
cd qtotop
cmake -B build
cd build
make
```