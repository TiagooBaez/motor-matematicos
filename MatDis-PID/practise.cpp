#include <iostream>
#include <cmath>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <iomanip>
#include <functional>

constexpr double PI = 3.141592;
constexpr double w=2*PI;

class ConfigAMPOP {
public:
    virtual std::vector<double>ProSignal(const std::vector<double>& signal_in)const=0;
    virtual ~ConfigAMPOP() = default;
};
class Funcion_Generador{
    private: 
    double dt,periodo,amplitud;
    public:
    Funcion_Generador(double Deltat,double T,double A):dt(Deltat),periodo(T),amplitud(A){} 
    //Onda cuadrada
    std::vector<double>Cuadrada(int num_muestras)const{
        
    }
};
class Amp_inversor : public ConfigAMPOP {
private:
    double R_in, R_f;

public:
    Amp_inversor(double rin, double rf) : R_in(rin), R_f(rf) {} 
    std::vector<double> ProSignal(const std::vector<double>& signal_in) const override{
        std::vector<double> SignalOut;
        SignalOut.reserve(signal_in.size());
        double cte = -(R_f / R_in);
        for (int i=0  ; i<signal_in.size();i++) {
            double amplificacion_inversora= cte*signal_in[i];
            SignalOut.push_back(amplificacion_inversora); 
        }
        return SignalOut;
    }
};
class Amp_Noinversor : public ConfigAMPOP {
private:    double R_in, R_f; 
public:
    Amp_Noinversor(double rin, double rf) : R_in(rin), R_f(rf) {}  
    std::vector<double> ProSignal(const std::vector<double>& signal_in) const override{
        std::vector<double> SignalOut;
        SignalOut.reserve(signal_in.size());
        double cte=1 + (R_f / R_in);
        for (int i=0 ; i< signal_in.size();i++) {
            double amplificacion_noinversora=cte*signal_in[i];
            SignalOut.push_back(amplificacion_noinversora);
        }
        return SignalOut; 
    } 
}; 
class Amp_Derivador :public ConfigAMPOP{
    private: double R, C,dt ;
    public:
    Amp_Derivador(double r,double c,double deltaT):R(r),C(c),dt(deltaT){}

    std::vector<double> ProSignal(const std::vector<double>& signal_in) const override{
        
        std::vector<double> SignalOut;
        SignalOut.reserve(signal_in.size());
        double cte=-R*C;
        for (int n=0 ;  n < signal_in.size()-1; n++ ) {
            double derivada=cte*(signal_in[n+1]-signal_in[n])/dt;
            SignalOut.push_back(derivada);
        }
        return SignalOut;} 
};
class Amp_integrador:public ConfigAMPOP{
    private: double R,C,dt;
    public:
    Amp_integrador(double r,double c, double deltat):R(r),C(c),dt(deltat){}
    std::vector<double>ProSignal(const std::vector<double>& signal_in)const override{
        std::vector<double>Signalout;
        Signalout.reserve(signal_in.size());
        double cte=-1/(R*C);
        double area_acumulada=0.0;
        for (int i = 0; i < signal_in.size(); i++)
        {
         area_acumulada+=signal_in[i]*dt;
         double integral = cte*area_acumulada;
         Signalout.push_back(integral); 
        }
        return Signalout;
    }
};

int main() {
    //Defino mis constantes;
    double r= 10;
    double c=0.01;
    double dt=0.0;

    Amp_Derivador miamp(r,c,dt);
    //Defino mi vector de puntos de muestreo
    std::vector<double> time;
    std::vector<double> waveIN;

    
    return 0;
    
}