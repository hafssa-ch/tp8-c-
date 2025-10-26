
#include <iostream>
#include <string>
using namespace std;

class SortieAudio {
public:
    virtual void ouvrir() = 0;
    virtual void jouer(const std::string& son) = 0;
    virtual void fermer() = 0;
    virtual ~SortieAudio() {
        cout << "Destruction de SortieAudio" << endl;
    }
};

class HautParleur : public SortieAudio {
public:
    void ouvrir() override {
        cout << "Haut-parleur ouvert" << endl;
    }
    void jouer(const std::string& son) override {
        cout << "Haut-parleur joue : " << son << endl;
    }
    void fermer() override {
        cout << "Haut-parleur fermé" << endl;
    }
};

class CasqueBT : public SortieAudio {
public:
    void ouvrir() override {
        cout << "Casque Bluetooth connecté" << endl;
    }
    void jouer(const std::string& son) override {
        cout << "Casque Bluetooth joue : " << son << endl;
    }
    void fermer() override {
        cout << "Casque Bluetooth déconnecté" << endl;
    }
};

class SortieHDMI : public SortieAudio {
public:
    void ouvrir() override {
        cout << "Sortie HDMI activée" << endl;
    }
    void jouer(const std::string& son) override {
        cout << "HDMI joue : " << son << endl;
    }
    void fermer() override {
        cout << "Sortie HDMI désactivée" << endl;
    }
};

void tester(SortieAudio* device) {
    device->ouvrir();
    device->jouer("musique.mp3");
    device->fermer();
}

int main() {
    SortieAudio* devices[3];
    devices[0] = new HautParleur();
    devices[1] = new CasqueBT();
    devices[2] = new SortieHDMI();

    for (int i = 0; i < 3; i++) {
        tester(devices[i]);
    }

    for (int i = 0; i < 3; i++) {
        delete devices[i];
    }

    return 0;
}
