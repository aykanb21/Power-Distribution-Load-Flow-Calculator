#include<iostream>
#include<string>
#include<math.h>
#include<vector>
#include"LoadFlow.h"

void LoadFlow::Init(std::string ver_name)
{
	std::cout << "\n" << "Versorgung " << ver_name << std::endl << "---------" << std::endl;
}

void Connector::DefineConnector(std::string con_name, std::string con_type, double con_length)
{
	name = con_name;
	type = con_type;
	if (length != 0)
		length = con_length;
}

void LoadFlow::Connect(VoltageLevel ss, Connector connector, bool addition_flag)
{
	//Defines connection of two voltage levels
		//Add P and Q to load flow
	if (addition_flag)
	{
		P_ges_ohne_lf += ss.P_ges_ohne_added;
		P_ges_mit_lf += ss.P_ges_mit_added;
		Q_ges_ohne_lf += ss.Q_ges_ohne_added;
		Q_ges_mit_lf += ss.Q_ges_mit_added;
	}
	else
	{
		P_ges_ohne_lf += ss.P_ges_ohne;
		P_ges_mit_lf += ss.P_ges_mit;
		Q_ges_ohne_lf += ss.Q_ges_ohne;
		Q_ges_mit_lf += ss.Q_ges_mit;
	}
		//Assign P,Q,S for connector
	AssignToCon(connector, P_ges_ohne_lf, P_ges_mit_lf, Q_ges_ohne_lf, Q_ges_mit_lf);
		//Write to memory for displaying load flow nodes
	if(addition_flag)
		WriteToMemory(ss.name_ss,ss.P_ges_ohne_added, ss.P_ges_mit_added, ss.Q_ges_ohne_added, ss.Q_ges_mit_added);
	else
		WriteToMemory(ss.name_ss, ss.P_ges_ohne, ss.P_ges_mit, ss.Q_ges_ohne, ss.Q_ges_mit);
		//Display
	Display(connector.name, connector.P, connector.Q, connector.S);
}

void LoadFlow::EndStation(VoltageLevel ss, Connector connector)
{
	//Defines a voltage level at the border
		//Assign P,Q and S for connector
	AssignToCon(connector, ss.P_ges_ohne, ss.P_ges_mit, ss.Q_ges_ohne, ss.Q_ges_mit);

		//Add to the load flow
	P_ges_ohne_lf += ss.P_ges_ohne;
	P_ges_mit_lf += ss.P_ges_mit;
	Q_ges_ohne_lf += ss.Q_ges_ohne;
	Q_ges_mit_lf += ss.Q_ges_mit;
		
		//Write to memory for displaying load flow nodes
	WriteToMemory(ss.name_ss,ss.P_ges_ohne, ss.P_ges_mit, ss.Q_ges_ohne, ss.Q_ges_mit);
		//Display
	Display(connector.name, connector.P, connector.Q, connector.S);
}

void LoadFlow::Independent(VoltageLevel ss, Connector connector)
{
	//Defines a border voltage level that is supplied independently from the load flow
		//Define P,Q,S for connector (same as EndStation function. Only difference is that P,Q,S are not added to the load flow)
	AssignToCon(connector, ss.P_ges_ohne, ss.P_ges_mit, ss.Q_ges_ohne, ss.Q_ges_mit);
		//Display
	Display(connector.name, connector.P, connector.Q, connector.S);
}

void LoadFlow::PlotFlow()
{
	for (auto it = node_name_memory.rbegin(); it !=node_name_memory.rend() ; ++it)
	{
		std::cout << *it << " | ";
	}
	std::cout << std::endl;
	for (int i = P_ohne_memory.size() - 1; i>=0; i--)
	{
		if (Q_ohne_memory[i] < 0)
		{
			std::cout << P_ohne_memory[i] << " " << Q_ohne_memory[i] << "j | ";
		}
		else
		{
			std::cout << P_ohne_memory[i] << "+ " << Q_ohne_memory[i] << "j | ";
		}
	}
	std::cout << std::endl;
	for (int i = P_mit_memory.size() - 1; i >= 0; i--)
	{
		if (Q_mit_memory[i] < 0)
		{
			std::cout << P_mit_memory[i] << " " << Q_mit_memory[i] << "j | ";
		}
		else
		{
			std::cout << P_mit_memory[i] << "+ " << Q_mit_memory[i] << "j | ";
		}
	}
	std::cout << std::endl;
}

void LoadFlow::AssignToCon(Connector &connector,double P_ohne, double P_mit, double Q_ohne, double Q_mit)
{
	if (pow(P_ohne, 2) + pow(Q_ohne, 2) > pow(P_mit, 2) + pow(Q_mit, 2))
	{
		connector.P = P_ohne;
		connector.Q = Q_ohne;
	}
	else
	{
		connector.P = P_mit;
		connector.Q = Q_mit;
	}
	connector.S = Round(sqrt(connector.P * connector.P + connector.Q * connector.Q));
}

double LoadFlow::Round(double number)
{
	return std::round(number * 10) / 10;
}

void LoadFlow::WriteToMemory(std::string node_name,double P_ohne, double P_mit, double Q_ohne, double Q_mit)
{
	//Write to node_name_memory
	node_name_memory.push_back(node_name);
	//Write to P_ohne_memory
	P_ohne_memory.push_back(P_ohne);
	//Write to P_mit_memory
	P_mit_memory.push_back(P_mit);
	//Write to Q_ohne_memory
	Q_ohne_memory.push_back(Q_ohne);
	//Write to Q_mit_memory
	Q_mit_memory.push_back(Q_mit);
}

void LoadFlow::Display(std::string con_name, double P, double Q, double S)
{
	//Displays apparent power for all connectors
	std::cout << "Connector " << con_name << std::endl<< "------"<< std::endl << "P= " << P << "MW" << std::endl << "Q= " << Q << "MVAr" << std::endl << "S= " << S << "MVA" << std::endl<<std::endl;
	//...
}
