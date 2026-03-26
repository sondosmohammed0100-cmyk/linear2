#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
using namespace std;


struct Equation {
    vector<string> varNames;     
    vector<float> coeffs;      
    float constant;            
};


float strToFloat(const string& s) {
    return atof(s.c_str());
}


void printEquation(Equation eq) {
    for (int i = 0; i < eq.varNames.size(); i++) {
        if (i > 0 && eq.coeffs[i] > 0) cout << "+";
        if (eq.coeffs[i] == 1) cout << eq.varNames[i];
        else if (eq.coeffs[i] == -1) cout << "-" << eq.varNames[i];
        else cout << eq.coeffs[i] << eq.varNames[i];
    }
    cout << "=" << eq.constant << endl;
}


Equation parseEquation(string line) {
    Equation eq;
    eq.constant = 0;

    string lhs = line.substr(0, line.find('='));
    string rhs = line.substr(line.find('=') + 1);

    string term = "";
    for (int i = 0; i < lhs.size(); i++) {
        char c = lhs[i];
        if (c == '+' || c == '-') {
            if (!term.empty()) {
                
                int pos = term.find('x');
                if (pos != string::npos) {
                    string coeffStr = term.substr(0, pos);
                    if (coeffStr == "" || coeffStr == "+") coeffStr = "1";
                    if (coeffStr == "-") coeffStr = "-1";
                    float coeff = strToFloat(coeffStr);
                    string varName = term.substr(pos);

                    bool found = false;
                    for (int j = 0; j < eq.varNames.size(); j++) {
                        if (eq.varNames[j] == varName) {
                            eq.coeffs[j] += coeff;
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        eq.varNames.push_back(varName);
                        eq.coeffs.push_back(coeff);
                    }
                }
                else {
                    eq.constant -= strToFloat(term);
                }
            }
            term = c;
        }
        else {
            term += c;
        }
    }
    if (!term.empty()) {
        int pos = term.find('x');
        if (pos != string::npos) {
            string coeffStr = term.substr(0, pos);
            if (coeffStr == "" || coeffStr == "+") coeffStr = "1";
            if (coeffStr == "-") coeffStr = "-1";
            float coeff = strToFloat(coeffStr);
            string varName = term.substr(pos);

            bool found = false;
            for (int j = 0; j < eq.varNames.size(); j++) {
                if (eq.varNames[j] == varName) {
                    eq.coeffs[j] += coeff;
                    found = true;
                    break;
                }
            }
            if (!found) {
                eq.varNames.push_back(varName);
                eq.coeffs.push_back(coeff);
            }
        }
        else {
            eq.constant -= strToFloat(term);
        }
    }

    eq.constant += strToFloat(rhs);
    return eq;
}

int main() {
    int n;
    cin >> n;
    cin.ignore();

    vector<Equation> equations;

    for (int i = 0; i < n; i++) {
        string line;
        getline(cin, line);
        Equation eq = parseEquation(line);
        equations.push_back(eq);
    }

    
    for (int i = 0; i < equations.size(); i++) {
        printEquation(equations[i]);
    }

    return 0;
}