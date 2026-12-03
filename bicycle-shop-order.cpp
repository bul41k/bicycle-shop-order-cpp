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

double calculateCategoryTotal(string categories[], double price[], int quantities[], int itemCount, string targetCategory) {
    double categoryTotal = 0.0;

    for (int i = 0; i < itemCount; i++) {
        if (categories[i] == targetCategory) {
            double lineTotal = calculateLineTotal(price[i], quantities[i]);
            double discount = calculateDiscount(lineTotal, quantities[i]);
            categoryTotal += (lineTotal - discount);

        }
    }

        return categoryTotal;
}

void printReportConsole(string category[], string names[], double price[], int quantity[], int itemCount) {

    cout << fixed << setprecision(2);

    cout << "\n PILNA UZSAKYMO ATASKAITA \n";
    cout << left << setw(12) << "Kategorija"
    << " | " << setw(30) << "Pavadinimas"
    << " | " << setw(10) << "Kaina"
    << " | " << setw(6) << "Kiekis"
    << " | " << setw(12) << "Suma pries"
    << " | " << setw(10) << "Nuolaida"
    << " | " << setw(12) << "Moketi" << endl;
    cout << string(105, '-') << endl;

    double totalBeforeDiscount = 0.0;
    double totalDiscount = 0.0;
    double totalFinal = 0.0;

    for (int i = 0; i < itemCount; i++) {
        double lineSum = calculateLineTotal(price[i], quantity[i]);
        double discount = calculateDiscount(lineSum, quantity[i]);
        double lineFinal = lineSum - discount;

        totalBeforeDiscount += lineSum;
        totalDiscount += discount;
        totalFinal += lineFinal;

        cout << left << setw(12) << category[i]
        << " | " << setw(30) << names[i]
        << " | " << setw(10) << price[i]
        << " | " << setw(6) << quantity[i]
        << " | " << setw(12) << lineSum
        << " | " << setw(10) << discount
        << " | " << setw(12) << lineFinal << endl;
    }

    cout << string(105, '=') << endl;
    cout << "VISO UZSAKYMO SUVESTINE:" << endl;
    cout << "Suma pries nuolaida: " << totalBeforeDiscount << " Eur" << endl;
    cout << "Nuolaida:            " << totalDiscount << " Eur" << endl;
    cout << "Moketine suma:       " << totalFinal << " Eur" << endl;

    cout << "\nSUMOS PAGAL KATEGORIJAS (PO NUOLAIDOS):" << endl;
    cout << "Dviraciai:                      " << calculateCategoryTotal(category, price, quantity, itemCount, "Dviraciai") << " Eur" << endl;
    cout << "Aksesuarai:                     " << calculateCategoryTotal(category, price, quantity, itemCount, "Aksesuarai") << " Eur" << endl;
    cout << "Dalys:                          " << calculateCategoryTotal(category, price, quantity, itemCount, "Dalys") << " Eur" << endl;
    cout << string(105, '=') << endl;
}

void saveReportToFile(string filename, string category[], string names[], double price[], int quantity[], int itemCount) {
    ofstream outFile(filename);

    if (!outFile.is_open()) {
        cout << "Klaida: nepavyko sukurti ataskaitos failo " << filename << "!" << endl;
        return;
    }

    outFile << fixed << setprecision(2);

    outFile << "=========== PILNA UZSAKYMO ATASKAITA ==========" << endl;
    outFile << left << setw(12) << "Kategorija"
    << " | " << setw(30) << "Pavadinimas"
    << " | " << setw(10) << "Kaina"
    << " | " << setw(10) << "Kiekis"
    << " | " << setw(12) << "Suma pries"
    << " | " << setw(10) << "Nuolaida"
    << " | " << setw(12) << "Moketi" << endl;
    outFile << string(105, '=') << endl;


    double totalBeforeDiscount = 0.0;
    double totalDiscount = 0.0;
    double totalFinal = 0.0;

    for (int i = 0; i < itemCount; i++) {
        double lineSum = calculateLineTotal(price[i], quantity[i]);
        double discount = calculateDiscount(lineSum, quantity[i]);
        double lineFinal = lineSum - discount;

        totalBeforeDiscount += lineSum;
        totalDiscount += discount;
        totalFinal += lineFinal;

        outFile << left << setw(12) << category[i]
        << " | " << setw(30) << names[i]
        << " | " << setw(10) << price[i]
        << " | " << setw(6) << quantity[i]
        << " | " << setw(12) << lineSum
        << " | " << setw(10) << discount
        << " | " << setw(12) << lineFinal << endl;
    }

    outFile << string(105, '=') << endl;
    outFile << "VISO UZSAKYMO SUVESTINE:" << endl;
    outFile << "Suma pries nuolaida: " << totalBeforeDiscount << " Eur" << endl;
    outFile << "Nuolaida:            " << totalDiscount << " Eur" << endl;
    outFile << "Moketine suma:       " << totalFinal << " Eur" << endl;

    outFile << "\nSUMOS PAGAL KATEGORIJAS (PO NUOLAIDOS):" << endl;
    outFile << "Dviraciai:                      " << calculateCategoryTotal(category, price, quantity, itemCount, "Dviraciai") << " Eur" << endl;
    outFile << "Aksesuarai:                     " << calculateCategoryTotal(category, price, quantity, itemCount, "Aksesuarai") << " Eur" << endl;
    outFile << "Dalys:                          " << calculateCategoryTotal(category, price, quantity, itemCount, "Dalys") << " Eur" << endl;
    outFile << string(105, '=') << endl;

    outFile.close();
    cout << "Ataskaita sekmingai issaugota faile " << filename << "\n!" << endl;


}

