#pragma once
#include <string>
using namespace std;

enum CARDTYPE { ADMINCARD, DEBIT, CREDIT };

class Card {
private:
    int Pin;
public:
    int ID;
    long CardNumber;
    CARDTYPE cardType;

    Card() { ID = 0; CardNumber = 0; Pin = 0; cardType = DEBIT; }

    void SetPin(int pin) { if (pin > 0 && pin <= 9999) Pin = pin; }
    int GetPin() { return Pin; }

    void SetValueByString(const string& line);  // Declaration
};
#pragma once
