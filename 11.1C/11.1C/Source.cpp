#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Vyvodyt vmist isnuyuchoho tekstovoho faylu na ekran.
// Povertaye true, yakshcho fayl vdalosya vidkryty i prochytaty, inakshe false.
bool PrintTXT(const char* fname)
{
    ifstream fin(fname); // vidkryvayemo fayl lyshe dlya zchytuvannya
    if (!fin.is_open())
    {
        return false;
    }

    string line;
    cout << "\n--- Vmist faylu \"" << fname << "\" ---\n";
    while (getline(fin, line)) // chytayemo fayl po ryadkakh
    {
        cout << line << endl;
    }
    cout << "------------------------------\n";

    fin.close();
    return true;
}

// Pereviryaye, chy ye u tekstovomu fayli vsi litery slova "while" (w, h, i, l, e).
// Povertaye true, yakshcho znaydeno vsi litery, inakshe false.
bool HasAllLettersOfWhile(const char* fname)
{
    ifstream fin(fname);
    if (!fin.is_open())
    {
        return false;
    }

    bool hasW = false;
    bool hasH = false;
    bool hasI = false;
    bool hasL = false;
    bool hasE = false;

    char ch;
    while (fin.get(ch)) // chytayemo fayl posymvolno
    {
        if (ch == 'w' || ch == 'W') hasW = true;
        else if (ch == 'h' || ch == 'H') hasH = true;
        else if (ch == 'i' || ch == 'I') hasI = true;
        else if (ch == 'l' || ch == 'L') hasL = true;
        else if (ch == 'e' || ch == 'E') hasE = true;

        // Yakshcho vsi 5 liter uzhe znaydeno - mozhna odrazu zavershyty
        if (hasW && hasH && hasI && hasL && hasE)
        {
            fin.close();
            return true;
        }
    }

    fin.close();
    return hasW && hasH && hasI && hasL && hasE;
}

int main()
{
    char fname[100];
    cout << "Vvedit im'ya isnuyuchoho faylu (napryklad, t.txt): ";
    cin >> fname;

    if (!PrintTXT(fname))
    {
        cerr << "Pomylka: ne vdalosya vidkryty fayl \"" << fname << "\"." << endl;
        return 1;
    }

    bool foundAll = HasAllLettersOfWhile(fname);

    if (foundAll)
    {
        cout << "U fayli ye vsi litery slova \"while\"." << endl;
    }
    else
    {
        cout << "U fayli NE vystachaye deyakhykh liter slova \"while\"." << endl;
    }

    return 0;
}