
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
using namespace std;

int main() {

    int LC = 0, ps = 0;

    vector<pair<string,int>> SYMTAB, LITTAB;
    vector<int> POOLTAB;

    string op[] = {"ADD", "MOVER", "MOVEM"};
    int val[] = {1, 4, 5};

    vector<string> prog = {
        "START 200",
        "MOVER AREG, ='5'",
        "MOVEM AREG, X",
        "MOVER BREG, ='2'",
        "ADD BREG, ='1'",
        "LTORG",
        "MOVER CREG, ='5'",
        "X DS 1",
        "Y DC '3'",
        "END"
    };

    cout << "--- INTERMEDIATE CODE ---\n";

    for (string l : prog) {

        for (char &x : l)
            if (x == ',') x = ' ';

        string a, b, c;
        stringstream(l) >> a >> b >> c;

        if (a == "START") {
            LC = stoi(b);
            cout << "    (AD,01) (C," << LC << ")\n";
        }

        else if (a == "LTORG" || a == "END") {

            cout << (a == "END" ? "    (AD,02)\n" : "    (AD,05)\n");

            if (ps < LITTAB.size())
                POOLTAB.push_back(ps + 1);

            for (int i = ps; i < LITTAB.size(); i++) {
                LITTAB[i].second = LC;
                cout << LC++ << " (DL,01) (C," << LITTAB[i].first[2] << ")\n";
            }

            ps = LITTAB.size();
        }

        else if (b == "DS" || b == "DC") {

            int i = 0;
            while (i < SYMTAB.size() && SYMTAB[i].first != a) i++;

            if (i == SYMTAB.size()) SYMTAB.push_back({a, LC});
            else SYMTAB[i].second = LC;

            if (b == "DS") {
                cout << LC << " (DL,02) (C," << c << ")\n";
                LC += stoi(c);
            }
            else
                cout << LC++ << " (DL,01) (C," << c[1] << ")\n";
        }

        else {

            int k = 0;
            while (k < 3 && op[k] != a) k++;

            cout << LC++ << " (IS," << val[k] << ") "
                 << b[0] - 'A' + 1 << " ";

            if (c[0] == '=') {

                int i = ps;
                while (i < LITTAB.size() && LITTAB[i].first != c) i++;

                if (i == LITTAB.size()) LITTAB.push_back({c, -1});

                cout << "(L," << i + 1 << ")\n";
            }

            else {

                int i = 0;
                while (i < SYMTAB.size() && SYMTAB[i].first != c) i++;

                if (i == SYMTAB.size()) SYMTAB.push_back({c, -1});

                cout << "(S," << i + 1 << ")\n";
            }
        }
    }

    cout << "\n--- SYMBOL TABLE ---\n";
    for (int i = 0; i < SYMTAB.size(); i++)
        cout << i+1 << "  " << SYMTAB[i].first << "  " << SYMTAB[i].second << "\n";

    cout << "\n--- LITERAL TABLE ---\n";
    for (int i = 0; i < LITTAB.size(); i++)
        cout << i+1 << "  " << LITTAB[i].first << "  " << LITTAB[i].second << "\n";

    cout << "\n--- POOL TABLE ---\n";
    for (int i = 0; i < POOLTAB.size(); i++)
        cout << "#" << i+1 << "  " << POOLTAB[i] << "\n";

    return 0;
}

