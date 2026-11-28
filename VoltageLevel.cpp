#include"VoltageLevel.h"
#include<iostream>
#include<string>
#include<math.h>

void VoltageLevel::Init(std::string ss_name)
{
	std::cout << std::endl << "Sammelschiene: " << ss_name << std::endl;
	std::cout << "----------------" << std::endl;
	name_ss = ss_name;
}

void VoltageLevel::Motor(std::string name, int amount, double P_mech, double eta, double cosphi)
{
	//Calculates motor P,Q
	float P_mot = 0.0;
	float Q_mot = 0.0;
	P_mot = Round(amount * P_mech / eta);
	Q_mot = Round(P_mot * tan(acos(cosphi)));
	//Add to total
	P_ges_ohne += P_mot;
	Q_ges_ohne += Q_mot;
	P_ges_mit += P_mot;
	Q_ges_mit += Q_mot;
	//Add motor to table
	AddToTable(name, P_mot, Q_mot, cosphi);
}

void VoltageLevel::Gen(std::string name, double S, double cosphi)
{
	//Calculates generator P,Q
	float P_gen = Round( - 1 * S * cosphi);
	float Q_gen = Round( - 1 * S * sin(acos(cosphi)));
	//Add to the voltage level total
	P_ges_mit += P_gen;
	Q_ges_mit += Q_gen;
	//Add generator to the table
	AddToTable(name, P_gen, Q_gen, cosphi);
}

void VoltageLevel::City(std::string name, double P, double Q, double S, double cosphi, std::string ind_kap)
{
	//Calculates city P and Q
	float P_city = P;
	float Q_city = Q;
	float S_city = S;
	if (cosphi != 0 && S != 0)
	{
		P_city = Round(S * cosphi);
		Q_city = Round(S * sin(acos(cosphi)));
	}
	else if (cosphi == 0 && S == 0)
	{
		P_city = Round(P_city);
		Q_city = Round(Q_city);
		cosphi = RoundCosphi(cos(atan(Q_city / P_city)));
	}
	else
	{
		if (cosphi == 0)
		{
			if (P != 0)
			{
				Q_city = Round(sqrt(S * S - P * P));
				cosphi = RoundCosphi(P / S);
			}
			else if (Q != 0)
			{
				P_city = Round(sqrt(S * S - Q * Q));
				cosphi = RoundCosphi(cos(asin(Q / S)));
			}
		}
		else if (S == 0)
		{
			if (P != 0)
			{
				Q_city = Round(P * tan(acos(cosphi)));
			}
			else if (Q != 0)
			{
				P_city = Round(Q / tan(acos(cosphi)));
			}
		}
	}
	if (ind_kap == "kap")
	{
		Q_city = -Q_city;
	}
	//Add to total
	P_ges_ohne += P_city;
	Q_ges_ohne += Q_city;
	P_ges_mit += P_city;
	Q_ges_mit += Q_city;
	//Add to table
	AddToTable(name, P_city, Q_city,cosphi);
}

void VoltageLevel::Windpark(double S)
{
	//P and Q = -S
	float P_wind = 0.0;
	float Q_wind = 0.0;
	P_wind = -S;
	Q_wind = -S;
	//Add to total
	P_ges_mit += P_wind;
	Q_ges_mit += Q_wind;
	//Add to table
	AddToTable("Windpark", P_wind, Q_wind,0);
}

void VoltageLevel::Komp(double Q)
{
	//P=0, Q= -Q
	float P_komp = 0.0;
	float Q_komp = -Q;
	Q_ges_ohne += Q_komp;
	Q_ges_mit += Q_komp;
	//Add to table
	AddToTable("Komp", P_komp, Q_komp,0);
}

void VoltageLevel::Fabr(std::string name, double P, double Q, double S, double cosphi)
{
	//Calculates factory P,Q
	City(name, P, Q, S, cosphi, "ind");
}

void VoltageLevel::Additional(VoltageLevel added_ss)
{
	//Takes other voltage levels into consideration

	P_ges_ohne_added = added_ss.P_ges_ohne + P_ges_ohne;
	P_ges_mit_added = added_ss.P_ges_mit + P_ges_mit;
	Q_ges_ohne_added = added_ss.Q_ges_ohne + Q_ges_ohne;
	Q_ges_mit_added = added_ss.Q_ges_mit + Q_ges_mit;
	//Add to table
	std::string add_designator = "Additional ";
	AddToTable(add_designator.append(added_ss.name_ss), 0, 0, 0);
}

void VoltageLevel::End()
{
	//Adds all P and Q values together
	std::cout << "----------------" << std::endl << "Total ohne Gen: P= " << P_ges_ohne << "  " << "Q= " << Q_ges_ohne << "  " << "S= " << Round(sqrt(P_ges_ohne * P_ges_ohne + Q_ges_ohne * Q_ges_ohne)) << std::endl;
	std::cout << "Total mit Gen: P= " << P_ges_mit << "  " << "Q= " << Q_ges_mit << "  " << "S= " << Round(sqrt(P_ges_mit * P_ges_mit + Q_ges_mit * Q_ges_mit)) << std::endl;
	std::cout << "----------------" << std::endl;
}

void VoltageLevel::AddToTable(std::string name, double P, double Q, double cosphi)
{
	//Adds an element to the table
	if (name.find("Additional") != std::string::npos)
	{
		std::cout << "Plus SS " << name.substr(name.find(" ") + 1) << ": " << "Total ohne Gen : P = " << P_ges_ohne_added << "  " << "Q = " << Q_ges_ohne_added << "  " << "S = " << Round(sqrt(P_ges_ohne_added * P_ges_ohne_added + Q_ges_ohne_added * Q_ges_ohne_added)) << std::endl;
		std::cout << "Total mit Gen: P= " << P_ges_mit_added << "  " << "Q= " << Q_ges_mit_added << "  " << "S= " << Round(sqrt(P_ges_mit_added * P_ges_mit_added + Q_ges_mit_added * Q_ges_mit_added)) << std::endl;
		std::cout << "----------------" << std::endl;
	}
	else
	{
		if(cosphi != 0)
			std::cout << name << " | " << "cosphi= "<< cosphi << " | " << "P= " << P << " | " << "Q= " << Q << std::endl;
		else if(cosphi < 0)
			std::cout << name << " | " << "cosphi= " << -cosphi << "kap | " << "P= " << P << " | " << "Q= " << Q << std::endl;
		else
			std::cout << name << " | " << "cosphi=   | " << "P= " << P << " | " << "Q= " << Q << std::endl;
	}
}

double VoltageLevel::Round(double number)
{
	//Rounds a number to its one decimal point (z.B. 48,893 to 48,9)
	return std::round(number * 10) / 10;
}

double VoltageLevel::RoundCosphi(double number)
{
	return std::round(number * 100) / 100;
}