//the following code defines the american option functions declared
//in the american option header file 

//in this version as the class inherits from the base class
//the parameters of the options are functions calling the private
//members data and the functions SetCommon (setting common parameters)
//and validate (validating parameters values) are all derived from the base class

//including the header file
#include "AmericanOption.h"
#include <cmath>
#include <stdexcept>


//Initializing all default values
AmericanOption::AmericanOption() : Option()
{

}


//Create option type
AmericanOption::AmericanOption(OptionType optionType) : Option(optionType)
{

}


//initializing the american option with the input values (assuming b != r)
void AmericanOption::init(double K_val, double sig_val, double r_val, double S_val, double b_val)
{
	SetCommon(K_val, sig_val, r_val, S_val, b_val);
}


//initializing the american option with the input values (assuming b = r)
void AmericanOption::init(double K_val, double sig_val, double r_val, double S_val)
{
	SetCommon(K_val, sig_val, r_val, S_val, r_val);
}

//initializing the american option with the input values adapting b depending on asset type 
void AmericanOption::init(double K_val, double sig_val, double r_val, double S_val, AssetType type, double q_or_rf)
{
	SetCommon(K_val, sig_val, r_val, S_val, type, q_or_rf);
}

//used to validate the input values (parameters)
void AmericanOption::Validate(double U) const
{
	ValidateCommon(U);
}

//defining the call price of the american option
double AmericanOption::CallPrice(double U) const
{ 
	Validate(U);

	const double r = Rate();
	const double sig = Volatility();
	const double K = Strike();
	const double b = CostOfCarry();

	double sig2 = sig * sig;
	double fac = (b / sig2) - 0.5; 
	fac *= fac;
	double y1 = 0.5 - (b / sig2) + sqrt(fac + (2.0 * r) / sig2);

	//if y1 equals 1 we return U
	if (1.0 == y1)
	{
		return U;
	}

	//after hitting an issue where price would explode
	//implementing a boudary and return U - K
	double Star = (y1 / (y1 - 1.0)) * K;
	if (U >= Star)
	{
		return U - K;
	}

	double fac2 = ((y1 - 1.0) * U) / (y1 * K);
	double c = (K * pow(fac2, y1)) / (y1 - 1.0);

	return c;
}

//defining the american put price
double AmericanOption::PutPrice(double U) const
{
	Validate(U);

	const double r = Rate();
	const double sig = Volatility();
	const double K = Strike();
	const double b = CostOfCarry();

	double sig2 = sig * sig;
	double fac = (b / sig2) - 0.5;
	fac *= fac;
	double y2 = 0.5 - (b / sig2) - sqrt(fac + (2.0 * r) / sig2);

	//return U if y2 equals 0
	if (0.0 == y2)
		return U;

	//after hitting an issue where price would explode
	//implementing a boudary and return K - U
	double Star = (y2 / (y2 - 1.0)) * K;
	if (U <= Star)
	{
		return K - U;
	}

	double fac2 = ((y2 - 1.0) * U) / (y2 * K);
	double p = (K * pow(fac2, y2)) / (1.0 - y2);

	return p;
}