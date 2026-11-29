#include <iostream>
#include <vector>
#include <string>
#include <sstream>
using namespace std;

int main() {

    vector<int> SYMTAB = {-1, 207, -1};
    vector<int> LITTAB = {204, 205, 206};

    vector<string> IC = {
        "    (AD,01) (C,200)",
        "200 (IS,4) 1 (L,1)",
        "201 (IS,5) 1 (S,1)",
        "202 (IS,4) 2 (L,2)",
        "203 (IS,1) 2 (L,3)",
        "    (AD,05)",
        "204 (DL,01) (C,5)",
        "205 (DL,01) (C,2)",
        "206 (DL,01) (C,1)",
        "207 (IS,4) 3 (L,1)",
        "208 (DL,02) (C,1)",
        "209 (DL,01) (C,3)",
        "    (AD,02)"
    };

    cout << "--- MACHINE CODE ---\n";

    for (string l : IC) {

        for (char &c : l)
            if (c == '(' || c == ')' || c == ',')
                c = ' ';

        stringstream ss(l);
        string a, b, c, d, e, f;

        ss >> a;

        if (a == "AD") continue;

        ss >> b >> c >> d >> e >> f;

        if (b == "AD") continue;

        if (b == "DL") {

            if (c == "01")
                cout << a << " 00 0 " << f << "\n";

        }

        else if (b == "IS") {

            int opcode = stoi(c);
            int reg = stoi(d);
            int addr = 0;

            if (e == "S")
                addr = SYMTAB[stoi(f) - 1];

            else if (e == "L")
                addr = LITTAB[stoi(f) - 1];

            cout << a << " 0" << opcode << " "
                 << reg << " " << addr << "\n";
        }
    }

    return 0;
}
