#include "Card.h"
#include <sstream>

void Card::SetValueByString(const string& line)
{
    stringstream ss(line);
    string token;

    if (!getline(ss, token, ',')) return;
    ID = stoi(token);

    if (!getline(ss, token, ',')) return;
    CardNumber = stol(token);

    if (!getline(ss, token, ',')) return;
    Pin = stoi(token);

    if (!getline(ss, token, ',')) return;
    cardType = (CARDTYPE)stoi(token);
}
