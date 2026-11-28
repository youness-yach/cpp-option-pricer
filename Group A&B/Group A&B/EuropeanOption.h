//the following code declares the functions linked to the european options

//this class inherits and gets derived from the option class which 
//is the base class defining the parameters of the options

//conditional definition
#ifndef EuropeanOption_hpp
#define EuropeanOption_hpp

//including proper libraries and using std

#include <string>
#include "OptionBaseClass.h"
using namespace std;

//start of class inheriting the AprroxGreek using finite difference method 
class EuropeanOption: public Option
{
//private members data/functions
private:
	//validating the underlying value
	void Validate(double U) const;

	//calculating d1 and d2 in price calculation
	//these will be plugged in the gaussian functions
	double D1(double U) const;
	double D2(double U) const;

	// Gaussian functions
	double n(double x) const;
	double N(double x) const;

	double T;		//Expiry date


//Public functions
public:

	//Default call option
	EuropeanOption();							
	//Create option type (explicit is used to stop a stray value
	//to be converted silently into an option)
	explicit EuropeanOption(OptionType optionType);	



	//initializations using overloading
	//on is taking 5 arguments and the other 6 (in case b is different than r)
	void init(double T, double K, double sig, double r, double S);
	void init(double T, double K, double sig, double r, double S, double b);
	//this one considers the asset type and adapts b
	void init(double T, double K, double sig, double r, double S, AssetType type, double q_or_rf = 0.0);

	//Functions that calculate option price and sensitivities
	double CallPrice(double U) const override;
	double PutPrice(double U) const override;


	//Functions that calculate option sensitivities
	//Delta
	double CallDelta(double U) const;
	double PutDelta(double U) const;
	double Delta(double U) const;
	double Delta(double U, OptionType type) const;

	//gamma
	double Gamma(double U) const;

	//put call parity functions
	//the parity difference with tolerance
	double ParityDifference(double U) const;
	//rebuilding a put from a call using parity equation
	double PutFromCall(double C, double U) const;
	//rebuilding call from put the same way
	double CallFromPut(double P, double U) const;
	//checking parity is satisfied 
	bool SatisfiesParity(double C, double P, double U, double tol = 1e-10) const;
		


}; //end of class

//end of condition
#endif