#include <iostream>
#include <cmath>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <iomanip>
#include <functional>

constexpr double PI = 3.141592653589793;
constexpr double w = 2 * PI;

// 1. CLASE BASE (Interfaz de Fourier)
class Fourier {
public: 
    virtual double IntegrarFx(const std::vector<double>& fx, int n, double Periodo, double dt) const = 0;
    virtual double IntegrarConSeno(const std::vector<double>& fx, int n, double Periodo, double dt) const = 0;
    virtual double IntegrarConCoseno(const std::vector<double>& fx, int n, double Periodo, double dt) const = 0;
    virtual ~Fourier() = default;
};

// 2. CLASE HIJA (Serie de Fourier)
class SerieFourier : public Fourier {
private:
    double A0, An, Bn, Periodo, dt;
    std::vector<double> coef_An;
    std::vector<double> coef_Bn; 

public:  
    SerieFourier() : A0(0), An(0), Bn(0), Periodo(0), dt(0) {}
    SerieFourier(double deltaT, double T) : A0(0.0), Periodo(T), dt(deltaT) {} 

    double IntegrarFx(const std::vector<double>& fx, int n, double Periodo, double dt) const override {
        int K = fx.size();
        double integral = 0.0;
        for (int i = 0; i < K; i++) {
            integral += fx[i] * dt;
        }
        return integral; 
    }

    double IntegrarConSeno(const std::vector<double>& fx, int n, double Periodo, double dt) const override {
        int K = fx.size();
        double omega = w / Periodo;
        double bnseno = 0.0;
        for (int i = 0; i < K; i++) {
            double t = i * dt;
            bnseno += fx[i] * std::sin(omega * t * n) * dt;
        }
        return bnseno; 
    }

    double IntegrarConCoseno(const std::vector<double>& fx, int n, double Periodo, double dt) const override {
        int K = fx.size();
        double omega = w / Periodo;
        double Ancos = 0.0;
        for (int i = 0; i < K; i++) {
            double t = i * dt;
            Ancos += fx[i] * std::cos(omega * t * n) * dt;
        }
        return Ancos; 
    }};

