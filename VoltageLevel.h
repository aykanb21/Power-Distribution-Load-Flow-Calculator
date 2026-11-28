#pragma once
#include<string>

class VoltageLevel {
public:
	void Init(std::string ss_name);
	void Motor(std::string name, int amount, double P_mech, double eta, double cosphi);
	void Gen(std::string name, double S, double cosphi);
	void City(std::string name, double P, double Q, double S, double cosphi, std::string ind_kap);
	void Windpark(double S);
	void Komp(double Q);
	void Fabr(std::string name, double P, double Q, double S, double cosphi);
	void Additional(VoltageLevel added_ss);
	void End();

	std::string name_ss;
	double P_ges_ohne = 0.0;
	double Q_ges_ohne = 0.0;
	double P_ges_mit = 0.0;
	double Q_ges_mit = 0.0;
	double P_ges_ohne_added = 0.0;
	double Q_ges_ohne_added = 0.0;
	double P_ges_mit_added = 0.0;
	double Q_ges_mit_added = 0.0;
private:
	void AddToTable(std::string name, double P, double Q, double cosphi);
	double Round(double number);
	double RoundCosphi(double number);
	/*double P_ges_ohne = 0.0;
	double Q_ges_ohne = 0.0;
	double P_ges_mit = 0.0;
	double Q_ges_mit = 0.0;*/
};
