//the following code delcares the american option functions
//for pricing and greeks including paramters

//this class inherits and gets derived from the option class which 
//is the base class defining the parameters of the options

//conditional definition
#ifndef AMERICANOPT_H
#define AMERICANOPT_H

//included header and library
#include <string>
#include "OptionBaseClass.h"

//using the namespace std 
using namespace std;

//start of class inheriting the AprroxGreek using finite difference method 
class AmericanOption: public Option
{
//private members data/functions
private:
	//validating the underlying value
	void Validate(double U) const;


public:
	//Default call option
	AmericanOption();
	//Create option type (explicit here stops a stray value to ne converted
	//into an option)
	explicit AmericanOption(OptionType optionType);

	//initializations using overloading
	//on is taking 4 arguments and the other 5 (in case b is different than r)
	void init(double K, double sig, double r, double S);
	void init(double K, double sig, double r, double S, double b);
	//this one considers the asset type and adapts b
	void init(double K, double sig, double r, double S, AssetType type, double q_or_rf = 0.0);

	//call and put prices (using override for proper inheritance)
	double CallPrice(double U) const override;
	double PutPrice(double U) const override;


}; //end of class

//end of condition
#endif
