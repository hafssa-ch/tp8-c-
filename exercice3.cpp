
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <sstream>
using namespace std;

class Plugin {
public:
    virtual string nom() const = 0;
    virtual string traiter(const string& texte) = 0;
    virtual ~Plugin() = default;

    static unique_ptr<Plugin> creerPlugin(const string& type);
};

class CorrecteurOrthographique : public Plugin {
public:
    string nom() const override { return "Correcteur Orthographique"; }
    string traiter(const string& texte) override {
        string resultat = texte;
        size_t pos;
        while ((pos = resultat.find("fote")) != string::npos) {
            resultat.replace(pos, 4, "faute");
        }
        return resultat;
    }
};

class TraducteurAnglais : public Plugin {
public:
    string nom() const override { return "Traducteur Anglais"; }
    string traiter(const string& texte) override {
        string resultat = texte;
        size_t pos;
        while ((pos = resultat.find("bonjour")) != string::npos) {
            resultat.replace(pos, 7, "hello");
        }
        while ((pos = resultat.find("monde")) != string::npos) {
            resultat.replace(pos, 5, "world");
        }
        return resultat;
    }
};

class AnalyseurStyle : public Plugin {
public:
    string nom() const override { return "Analyseur de Style"; }
    string traiter(const string& texte) override {
        stringstream ss(texte);
        string mot, copie;
        int longueurPhrase = 0;
        while (ss >> mot) {
            copie += mot + " ";
            longueurPhrase++;
            if (mot.find('.') != string::npos) {
                if (longueurPhrase > 12) {
                    copie += "[Phrase trop longue] ";
                }
                longueurPhrase = 0;
            }
        }
        return copie;
    }
};

unique_ptr<Plugin> Plugin::creerPlugin(const string& type) {
    if (type == "Correcteur") return make_unique<CorrecteurOrthographique>();
    if (type == "Traducteur") return make_unique<TraducteurAnglais>();
    if (type == "Style") return make_unique<AnalyseurStyle>();
    return nullptr;
}

int main() {
    string texte = "bonjour monde! Voici une fote dans le texte. Cette phrase est volontairement trop longue pour tester l'analyseur de style.";

    vector<unique_ptr<Plugin>> plugins;
    plugins.push_back(Plugin::creerPlugin("Correcteur"));
    plugins.push_back(Plugin::creerPlugin("Traducteur"));
    plugins.push_back(Plugin::creerPlugin("Style"));

    string texteModifie = texte;
    for (auto& p : plugins) {
        texteModifie = p->traiter(texteModifie);
        cout << "[" << p->nom() << "] : " << texteModifie << "\n\n";
    }

    return 0;
}
