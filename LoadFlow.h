#pragma once
#include<string>
#include<vector>
#include"VoltageLevel.h"

struct Connector {
	void DefineConnector(std::string con_name, std::string con_type, double con_length);
	std::string name;
	std::string type;
	double length=0.0;
	double P = 0.0;
	double Q = 0.0;
	double S = 0.0;
};

class LoadFlow {
public:
	void Init(std::string ver_name);
	void Connect(VoltageLevel ss, Connector connector, bool addition_flag);
	void EndStation(VoltageLevel ss, Connector connector);
	void Independent(VoltageLevel ss, Connector connector);
	void PlotFlow();
private:
	double Round(double number);
	void AssignToCon(Connector &connector, double P_ohne, double P_mit, double Q_ohne, double Q_mit);
	void WriteToMemory(std::string node_name,double P_ohne, double P_mit, double Q_ohne, double Q_mit);
	void Display(std::string con_name, double P, double Q, double S);
	double P_ges_ohne_lf = 0.0;
	double Q_ges_ohne_lf = 0.0;
	double P_ges_mit_lf = 0.0;
	double Q_ges_mit_lf = 0.0;
	std::vector<std::string> node_name_memory;
	std::vector<double> P_ohne_memory;
	std::vector<double> P_mit_memory;
	std::vector<double> Q_ohne_memory;
	std::vector<double> Q_mit_memory;
};
