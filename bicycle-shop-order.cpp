#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

const int MAX_ITEMS = 100;

double calculateLineTotal(double price, int quantity) {
    return price * quantity;
}

double calculateDiscount(double lineTotal, int quantity) {
    if (quantity >= 10) {
        return lineTotal * 0.10;
    }
    return 0.0;
}

int readDataFromFile(string filename, string category[], string names[], double price[], int quantity[]) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Klaida: nepavyko atidaryti duomenu failo!" << endl;
        return -1;
    }

    int count;

    if (!(file >> count) || count < 1 || count > MAX_ITEMS) {
        cout << "Klaida: neteisingas irasu skaicius faile!" << endl;
        file.close();
        return -1;
    }
    file.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < count; i++) {
        getline(file, category[i], ';');
        getline(file, names[i], ';');

        file >> price[i];
        file.ignore(1, ';');

        file >> quantity[i];

        if (!file) {
            cout << "Klaida: nepavyko nuskaityti " << i+1 << "-os prekes duomenu" << endl;
            file.close();
            return -1;
        }

        if (price[i] <= 0 || quantity[i] <= 0) {
            cout << "Klaida: kaina ir kiekis turi buti teigiami skaiciai!" << endl;
            file.close();
            return -1;
        }

        if (category[i] != "Dviraciai" && category[i] != "Dalys" && category[i] != "Aksesuarai") {
            cout << "Klaida: neteisinga prekes kategorija!" << endl;
            file.close();
            return -1;
        }


        file.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    file.close();
    return count;
}
