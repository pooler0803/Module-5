#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <cctype>   // for isdigit

using namespace std;

// Federal tax rate based on salary brackets
double getFederalTaxRate(double salary) {
    if (salary < 5000) return 0.0;
    else if (salary <= 9999.99) return 0.06;
    else if (salary <= 19999.99) return 0.15;
    else if (salary <= 39999.99) return 0.20;
    else if (salary <= 59999.99) return 0.25;
    else return 0.30;
}

// Helper: check if string is numeric
bool isNumber(const string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

// Helper: join tokens into one string
string join(const vector<string>& v, size_t start) {
    string out;
    for (size_t i = start; i < v.size(); ++i) {
        if (i > start) out += " ";
        out += v[i];
    }
    return out;
}

int main() {
    ifstream infile("employees.txt");
    if (!infile) {
        cerr << "Error opening file.\n";
        return 1;
    }

    string line;
    cout << fixed << setprecision(2);

    while (getline(infile, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string ssn, first, middle, last, retireFlag;
        double salary;
        int insured;

        // 1) SSN
        if (!(ss >> ssn)) {
            cerr << "Bad line (no SSN): " << line << "\n";
            continue;
        }

        // 2) Gather name tokens until salary (first numeric)
        vector<string> tokens;
        string tok;
        while (ss >> tok) {
            if (isNumber(tok)) {
                salary = stod(tok);
                break;
            }
            tokens.push_back(tok);
        }

        if (tokens.size() < 2 || !ss) {
            cerr << "Bad line (name/salary): " << line << "\n";
            continue;
        }

        // 3) Remaining fields
        if (!(ss >> insured >> retireFlag)) {
            cerr << "Bad line (insured/flag): " << line << "\n";
            continue;
        }

        // 4) Name formatting
        first = tokens[0];
        if (tokens.size() == 2) {
            middle = "";
            last = tokens[1];
        } else {
            middle = tokens[1];
            last   = join(tokens, 2);  // support multi-word last names
        }

        string mi = middle.empty() ? "" : string(1, middle[0]) + ".";
        string formattedName = last + ", " + first + (mi.empty() ? "" : " " + mi);

        // 5) Deductions
        double fedTax     = salary * getFederalTaxRate(salary);
        double stateTax   = salary * 0.06;
        double insurance  = insured * 100;
        double retirement = (retireFlag == "Y") ? salary * 0.06 : 0;

        double netAnnual  = salary - (fedTax + stateTax + insurance + retirement);
        double monthlyPay = netAnnual / 12.0;

        // 6) Output
        cout << "SSN: " << ssn
             << " | Name: " << formattedName
             << " | Monthly Pay: $" << monthlyPay << "\n";
    }

    infile.close();
    return 0;
}