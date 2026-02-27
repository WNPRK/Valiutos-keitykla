#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <sstream>

using namespace std;

// Valiutø kursai (Currency rates)
const double GBP_BENDRAS = 0.8729;
const double GBP_PIRKTI = 0.8600;
const double GBP_PARDUOTI = 0.9220;

const double USD_BENDRAS = 1.1793;
const double USD_PIRKTI = 1.1460;
const double USD_PARDUOTI = 1.2340;

const double INR_BENDRAS = 104.6918;
const double INR_PIRKTI = 101.3862;
const double INR_PARDUOTI = 107.8546;

// Funkcijø prototipai (Function prototypes)
string RodytiMeniu();
string AtliktiPalyginima();
string AtliktiPirkima();
string AtliktiPardavima();
string PasirinktiValiuta();
double GautiBendraKursa(const string& valiuta);
double GautiPirkimoKursa(const string& valiuta);
double GautiPardavimoKursa(const string& valiuta);
double IvestiSuma(const string& pranesimas);

int main()
{
    cout << "=====================================" << endl;
    cout << "       VALIUTOS KEITYKLA " << endl;
    cout << "=====================================" << endl;

    bool arTesti = true;

    while (arTesti)
    {
        string meniuRezultatas = RodytiMeniu();

        if (meniuRezultatas == "0")
        {
            arTesti = false;
            cout << "Viso gero!" << endl;
        }
        else if (meniuRezultatas == "1")
        {
            string palyginimoRezultatas = AtliktiPalyginima();
            cout << palyginimoRezultatas << endl;
        }
        else if (meniuRezultatas == "2")
        {
            string pirkimoRezultatas = AtliktiPirkima();
            cout << pirkimoRezultatas << endl;
        }
        else if (meniuRezultatas == "3")
        {
            string pardavimoRezultatas = AtliktiPardavima();
            cout << pardavimoRezultatas << endl;
        }
        else
        {
            cout << "Neteisingas pasirinkimas. Bandykite dar karta." << endl;
        }
    }

    return 0;
}

string RodytiMeniu()
{
    cout << "\nPasirinkite veiksma:" << endl;
    cout << "1 - Palyginti valiutos kursa" << endl;
    cout << "2 - Pirkti valiuta" << endl;
    cout << "3 - Parduoti valiuta" << endl;
    cout << "0 - Iseiti is programos" << endl;
    cout << "Jusu pasirinkimas: ";

    string pasirinkimas;
    getline(cin, pasirinkimas);
    return pasirinkimas;
}

double IvestiSuma(const string& pranesimas)
{
    double suma;
    cout << pranesimas;

    while (!(cin >> suma) || suma <= 0)
    {
        cout << "Neteisingai ivesta suma! Prasome ivesti teigiama skaiciu: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return suma;
}

string AtliktiPalyginima()
{
    string result = "\n--- VALIUTOS KURSO PALYGINIMAS ---\n";

    string valiuta = PasirinktiValiuta();
    if (valiuta == "ERROR") return "Neteisingas valiutos pasirinkimas!";

    double suma = IvestiSuma("Iveskite suma EUR: ");

    double kursas = GautiBendraKursa(valiuta);
    double gautaSuma = suma * kursas;

    // Nustatome formatavima
    stringstream stream;
    stream << fixed << setprecision(4);
    stream << result;
    stream << "1 EUR = " << kursas << " " << valiuta << "\n";
    stream << fixed << setprecision(2);
    stream << suma << " EUR = " << gautaSuma << " " << valiuta;

    return stream.str();
}

string AtliktiPirkima()
{
    string result = "\n--- VALIUTOS PIRKIMAS ---\n";

    string valiuta = PasirinktiValiuta();
    if (valiuta == "ERROR") return "Neteisingas valiutos pasirinkimas!";

    double sumaEur = IvestiSuma("Iveskite suma EUR, kuria norite iskeisti i " + valiuta + ": ");

    double kursas = GautiPirkimoKursa(valiuta);
    double gautaValiuta = sumaEur * kursas;

    stringstream stream;
    stream << fixed << setprecision(4);
    stream << result;
    stream << "Pirkimo kursas: 1 EUR = " << kursas << " " << valiuta << "\n";
    stream << fixed << setprecision(2);
    stream << "Uz " << sumaEur << " EUR gausite " << gautaValiuta << " " << valiuta;

    return stream.str();
}

string AtliktiPardavima()
{
    string result = "\n--- VALIUTOS PARDAVIMAS ---\n";

    string valiuta = PasirinktiValiuta();
    if (valiuta == "ERROR") return "Neteisingas valiutos pasirinkimas!";

    double sumaValiuta = IvestiSuma("Iveskite suma " + valiuta + ", kuria norite parduoti: ");

    double kursas = GautiPardavimoKursa(valiuta);
    double gautiEurai = sumaValiuta / kursas;

    stringstream stream;
    stream << fixed << setprecision(4);
    stream << result;
    stream << "Pardavimo kursas: 1 " << valiuta << " = " << kursas << " EUR\n";
    stream << fixed << setprecision(2);
    stream << "Uz " << sumaValiuta << " " << valiuta << " gausite " << gautiEurai << " EUR";

    return stream.str();
}

string PasirinktiValiuta()
{
    while (true)
    {
        cout << "Pasirinkite valiuta:" << endl;
        cout << "1 - GBP (Didziosios Britanijos svaras)" << endl;
        cout << "2 - USD (JAV doleris)" << endl;
        cout << "3 - INR (Indijos rupija)" << endl;
        cout << "Jusu pasirinkimas: ";

        string pasirinkimas;
        getline(cin, pasirinkimas);

        if (pasirinkimas == "1")
            return "GBP";
        else if (pasirinkimas == "2")
            return "USD";
        else if (pasirinkimas == "3")
            return "INR";
        else
            cout << "Neteisingas pasirinkimas. Bandykite dar karta." << endl;
    }
}

double GautiBendraKursa(const string& valiuta)
{
    if (valiuta == "GBP")
        return GBP_BENDRAS;
    else if (valiuta == "USD")
        return USD_BENDRAS;
    else if (valiuta == "INR")
        return INR_BENDRAS;
    else
        return 0;
}

double GautiPirkimoKursa(const string& valiuta)
{
    if (valiuta == "GBP")
        return GBP_PIRKTI;
    else if (valiuta == "USD")
        return USD_PIRKTI;
    else if (valiuta == "INR")
        return INR_PIRKTI;
    else
        return 0;
}

double GautiPardavimoKursa(const string& valiuta)
{
    if (valiuta == "GBP")
        return GBP_PARDUOTI;
    else if (valiuta == "USD")
        return USD_PARDUOTI;
    else if (valiuta == "INR")
        return INR_PARDUOTI;
    else
        return 0;
}