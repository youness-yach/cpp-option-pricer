//the following code implements the structure of the option parameters

//conditional definition
#ifndef PARAMS_H
#define PARAMS_H

//including asset type to be recognized 
#include "AssetType.h"

//defining the struture of the option parameters
//this will allow calling the values by name
struct OptionParams
{
	//time to expiry
	double T = 0.0;
	//strike
	double K = 0.0;
	//volatility
	double sig = 0.0;
	//interest rate
	double r = 0.0;
	//spot / underlying
	double S = 0.0;
	//call price
	double C = 0.0;
	//put price
	double P = 0.0;
	//Asset Type consider
	AssetType type = AssetType::Stock;
	//depending on asset type 
	//dividend or foreign rate if any
	double q_or_rf = 0.0;

}; //end of struct

//end of condition
#endif
