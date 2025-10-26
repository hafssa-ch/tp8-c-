
#include <iostream>
#include <vector>
#include <memory>
#include <cmath>
using namespace std;

struct Vec3 {
    float x, y, z;
    Vec3(float a=0, float b=0, float c=0) : x(a), y(b), z(c) {}
    Vec3 operator-(const Vec3& v) const { return Vec3(x - v.x, y - v.y, z - v.z); }
    float norme() const { return sqrt(x*x + y*y + z*z); }
    Vec3 normaliser() const {
        float n = norme();
        return (n > 0) ? Vec3(x/n, y/n, z/n) : Vec3(0,0,0);
    }
    float dot(const Vec3& v) const { return x*v.x + y*v.y + z*v.z; }
};

class Lumiere {
public:
    virtual float intensite(const Vec3& position) const = 0;
    virtual ~Lumiere() = default;
};

class LumiereDirectionnelle : public Lumiere {
    Vec3 direction;
    float intensiteBase;
public:
    LumiereDirectionnelle(const Vec3& dir, float i=1.0f) : direction(dir.normaliser()), intensiteBase(i) {}
    float intensite(const Vec3& position) const override {
        return intensiteBase; 
    }
};

class LumierePonctuelle : public Lumiere {
    Vec3 position;
    float intensiteBase;
public:
    LumierePonctuelle(const Vec3& pos, float i=1.0f) : position(pos), intensiteBase(i) {}
    float intensite(const Vec3& p) const override {
        float dist = (p - position).norme();
        return intensiteBase / (1 + dist*dist); // atténuation quadratique
    }
};

class LumiereSpot : public Lumiere {
    Vec3 position;
    Vec3 direction;
    float angleMax; // en radians
    float intensiteBase;
public:
    LumiereSpot(const Vec3& pos, const Vec3& dir, float angleDeg, float i=1.0f)
        : position(pos), direction(dir.normaliser()), angleMax(angleDeg * 3.14159f / 180.0f), intensiteBase(i) {}
    float intensite(const Vec3& p) const override {
        Vec3 dirPoint = (p - position).normaliser();
        float cosAngle = direction.dot(dirPoint);
        float cosMax = cos(angleMax);
        return (cosAngle >= cosMax) ? intensiteBase * cosAngle : 0.0f;
    }
};

float calculerEclairage(const Vec3& point, const vector<unique_ptr<Lumiere>>& lumieres) {
    float total = 0.0f;
    for (const auto& l : lumieres) {
        total += l->intensite(point);
    }
    return total;
}

int main() {
    vector<unique_ptr<Lumiere>> lumieres;
    lumieres.push_back(make_unique<LumiereDirectionnelle>(Vec3(0,-1,0), 0.5f));
    lumieres.push_back(make_unique<LumierePonctuelle>(Vec3(2,2,0), 1.0f));
    lumieres.push_back(make_unique<LumiereSpot>(Vec3(0,5,0), Vec3(0,-1,0), 30.0f, 2.0f));

    vector<Vec3> points = { Vec3(0,0,0), Vec3(1,1,0), Vec3(3,0,0) };

    for (const auto& p : points) {
        cout << "Eclairage en (" << p.x << "," << p.y << "," << p.z << ") = "
             << calculerEclairage(p, lumieres) << endl;
    }

    return 0;
}
