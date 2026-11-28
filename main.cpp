#include<iostream>
#include<string>
#include<math.h>
#include"VoltageLevel.h"
#include"LoadFlow.h"

int main(int argc, char* argv[])
{
	//Sammelschiene Definition

	//Individual Parameter
	double eta = 0.9;
	double cosphi = 0.8;
	// Template:
	
	/*VoltageLevel kV_10;
	kV_10.Init("10kV");
	kV_10.City();
	kV_10.City();
	kV_10.City();
	kV_10.City();
	kV_10.City();
	kV_10.Motor();
	kV_10.Motor();
	kV_10.End();

	VoltageLevel kV_20;
	kV_20.Init("20kV");
	kV_20.City();
	kV_20.City();
	kV_20.City();
	kV_20.City();
	kV_20.Motor();
	kV_20.Motor();
	kV_20.Gen();
	kV_20.Gen();
	kV_20.End();

	VoltageLevel kV_30;
	kV_30.Init("30kV");
	kV_30.City();
	kV_30.City();
	kV_30.City();
	kV_30.City();
	kV_30.Motor();
	kV_30.Motor();
	kV_30.Gen();
	kV_30.Gen();
	kV_30.End();

	VoltageLevel kV_30O;
	kV_30O.Init("30kVO");
	kV_30O.City();
	kV_30O.City();
	kV_30O.City();
	kV_30O.City();
	kV_30O.Motor();
	kV_30O.Motor();
	kV_30O.Gen();
	kV_30O.Gen();
	kV_30O.End();

	VoltageLevel kV_110;
	kV_110.Init("110kV");
	kV_110.City();
	kV_110.City();
	kV_110.City();
	kV_110.City();
	kV_110.Motor();
	kV_110.Motor();
	kV_110.Gen();
	kV_110.Gen();
	kV_110.End();

	VoltageLevel kV_220;
	kV_220.Init("220kV");
	kV_220.City();
	kV_220.City();
	kV_220.City();
	kV_220.City();
	kV_220.Motor();
	kV_220.Motor();
	kV_220.Gen();
	kV_220.Gen();
	kV_220.End();*/

	VoltageLevel kV_10;
	kV_10.Init("10kV");
	kV_10.City("N-Dorf",3,0.58,0,0,"ind");
	kV_10.City("W-Dorf",0,0,4,0.68,"ind");
	kV_10.City("S-Dorf",0,0.3,6,0,"ind");
	kV_10.City("O-Dorf",0,0,3.3,0.82,"ind");
	kV_10.Motor("M71-77",7,0.493,0.76,0.89);
	kV_10.End();

	VoltageLevel kV_20;
	kV_20.Init("20kV");
	kV_20.City("C-Stadt",12.2,4,0,0,"ind");
	kV_20.City("D-Stadt",0,5.4,7,0,"kap");
	kV_20.City("E-Stadt",0,0,9,0.8,"kap");
	kV_20.City("F-Stadt",6.8,1.3,0,0,"ind");
	kV_20.End();

	VoltageLevel kV_30W;
	kV_30W.Init("30kVW");
	kV_30W.City("B-Stadt",0,4,8.1,0,"ind");
	kV_30W.Komp(10);
	kV_30W.Motor("M0-11",12,2.919,eta,cosphi);
	kV_30W.End();
	kV_30W.Additional(kV_20);

	VoltageLevel kV_30;
	kV_30.Init("30kV");
	kV_30.Motor("M12-43",32,1.458,eta,cosphi);
	kV_30.Motor("M44-70",27,1.394,eta,cosphi);
	kV_30.Windpark(12);
	kV_30.Fabr("Autofabr",15.7,3.7,0,0);
	kV_30.End();

	VoltageLevel kV_30O;
	kV_30O.Init("30kVO");
	kV_30O.Gen("Gen1",73,cosphi);
	kV_30O.Gen("Gen2",70,cosphi);
	kV_30O.End();
	kV_30O.Additional(kV_20);

	VoltageLevel kV_110;
	kV_110.Init("110kV");
	kV_110.City("A-Stadt",14.1,0,0,0.8,"kap");
	kV_110.End();

	VoltageLevel kV_220;
	kV_220.Init("220kV");
	kV_220.Gen("Gen3",51,cosphi);
	kV_220.End();

	//Connector definitions

	/*Connector TSO;
	TSO.DefineConnector("TSO","trafo",0);

	Connector TO;
	TO.DefineConnector("TOst","trafo",0);

	Connector TMitte;
	TMitte.DefineConnector("T-Mitte=FLM","trafo",0);

	Connector TW;
	TW.DefineConnector("TWest=KabelN", "trafo", 0);

	Connector TS;
	TS.DefineConnector("TS", "trafo", 0);

	Connector KabN;
	KabN.DefineConnector("KabelN","kab",2.9);

	Connector Kab110;
	Kab110.DefineConnector("Kab110","kab",24);

	Connector KabSW;
	KabSW.DefineConnector("KabelSW", "kab", 8.3);

	Connector FLM;
	FLM.DefineConnector("FL-M=T-Mitte","fl",6.7);

	Connector FLS;
	FLS.DefineConnector("FL-S=T-Sued", "fl",35);*/

	Connector TO;
	TO.DefineConnector("TO=FL220", "trafo", 0);

	Connector TNO;
	TNO.DefineConnector("TNO", "trafo", 0);

	Connector TNW;
	TNW.DefineConnector("TNW", "trafo", 0);

	Connector TW;
	TW.DefineConnector("TW", "trafo", 0);

	Connector TS;
	TS.DefineConnector("TS", "trafo", 0);

	Connector Kab110;
	Kab110.DefineConnector("Kab110", "kab", 32.9);

	Connector Kab30;
	Kab30.DefineConnector("Kabel30", "kab", 16.2);

	Connector FL220;
	FL220.DefineConnector("FL220=TO", "fl", 81);

	Connector FL30;
	FL30.DefineConnector("FL30", "fl", 9.5);

	//Lastfluss Berechnung
	std::cout << "\n" << "LASTFLUSS BERECHNUNG" << std::endl << "---------" << std::endl;

	LoadFlow LSO_110;
	LSO_110.Init("110kV LSO geschlossen");
	LSO_110.EndStation(kV_10, TS);
	LSO_110.Connect(kV_220, FL220,0);
	LSO_110.Connect(kV_30O, Kab30, 1);
	LSO_110.Connect(kV_30, FL30, 0);
	LSO_110.Connect(kV_30W, TW, 0);
	LSO_110.Connect(kV_110, Kab110, 0);
	LSO_110.PlotFlow();

	LoadFlow ver220;
	ver220.Init("220kV");
	ver220.EndStation(kV_110, TW);
	ver220.Connect(kV_30W, FL30, 1);
	ver220.Connect(kV_30, Kab30, 0);
	ver220.Connect(kV_30O, TO, 0);
	ver220.Independent(kV_10,TS);
	ver220.PlotFlow();

	return 0;
}
