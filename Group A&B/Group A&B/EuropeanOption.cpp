//the following code is defining the bodies of the 
//functions declared in the EuropeanOption header

//in this version as the class inherits from the base class
//the parameters of the options are functions calling the private
//members data and the functions SetCommon (setting common parameters)
//and validate (validating parameters values) are all derived from the base class

//including proper header and libraries
//also including boost math header for normal distrib
#include "EuropeanOption.h"
#include <cmath>
#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <boost/math/distributions/normal.hpp>
#include <boost/math/distributions.hpp> 

//defining the normal pdf function at x
double EuropeanOption::n(double x) const
{
	//using the boost library with parameters mean 0 and std 1 for the normal distrib
	boost::math::normal_distribution<double> std_normal(0.0, 1.0);
	//returning the pdf at x
	return boost::math::pdf(std_normal, x);

}

//defining the normal pdf function until x
double EuropeanOption::N(double x) const
{ 
	//using the boost library with parameters mean 0 and std 1 for the normal distrib
	boost::math::normal_distribution<double> std_normal(0.0, 1.0);
	//returning the cdf until x
	return boost::math::cdf(std_normal, x);

}

//Initializing all default values
EuropeanOption::EuropeanOption() : Option(), T(0.5)
{	

}

//Create option type
EuropeanOption::EuropeanOption(OptionType optionType) : Option(optionType), T(0.5)
{	
	
}

//initializing the european option with the input values (assuming b != r)
void EuropeanOption::init(double T_val, double K_val, double sig_val, double r_val, double S_val, double b_val)
{
	T = T_val;
	SetCommon(K_val, sig_val, r_val, S_val, b_val);
}


//initializing the european option with the input values (assuming b = r)
void EuropeanOption::init(double T_val, double K_val, double sig_val, double r_val, double S_val)
{
	T = T_val;
	SetCommon(K_val, sig_val, r_val, S_val, r_val);		//b = r
}

//initializing the european option with the input values adapting b depending on asset type 
void EuropeanOption::init(double T_val, double K_val, double sig_val, double r_val, double S_val, AssetType type, double q_or_rf)
{
	T = T_val;
	SetCommon(K_val, sig_val, r_val, S_val, type, q_or_rf);
}

//used to validate the input values (parameters)
void EuropeanOption::Validate(double U) const
{
	if (!(T > 0.0))
	{
		throw invalid_argument("EuropeanOption: expiry T must be > 0");
	}
	ValidateCommon(U);
}

//calculating d1 
double EuropeanOption::D1(double U) const
{
	Validate(U);
	const double sig = Volatility();
	double tmp = sig * sqrt(T);
	return (log(U / Strike()) + (CostOfCarry() + (sig * sig) * 0.5) * T) / tmp;
}

//calculating d2
double EuropeanOption::D2(double U) const
{
	return D1(U) - Volatility() * sqrt(T);
}

// Kernel Functions (Haug)

//calculating the call price
double EuropeanOption::CallPrice(double U) const
{
	const double r = Rate();
	const double b = CostOfCarry();
	return (U * exp((b - r) * T) * N(D1(U))) - (Strike() * exp(-r * T) * N(D2(U)));
}

//calculating the put price
double EuropeanOption::PutPrice(double U) const
{
	const double r = Rate();
	const double b = CostOfCarry();
	return (Strike() * exp(-r * T) * N(-D2(U))) - (U * exp((b - r) * T) * N(-D1(U)));
}

//calculating the delta for a call
double EuropeanOption::CallDelta(double U) const
{
	return exp((CostOfCarry() - Rate()) * T) * N(D1(U));
}

//calculating the delta for a put 
double EuropeanOption::PutDelta(double U) const
{
	return exp((CostOfCarry() - Rate()) * T) * (N(D1(U)) - 1.0);
}

//calculating the delta depending the option type
double EuropeanOption::Delta(double U) const
{
	return Delta(U, OptType());
}


double EuropeanOption::Delta(double U, OptionType type) const
{
	if (type == OptionType::Call)
	{
		return CallDelta(U);
	}
	else if (type == OptionType::Put)
	{
		return PutDelta(U);
	}
	else
	{
		throw std::invalid_argument("EuropeanOption type must be C or P");
	}

}



//gamma (same for call and put options of same parameters
double EuropeanOption::Gamma(double U) const
{
	double d1 = D1(U);					// validates the input first
	double tmp = Volatility() * sqrt(T);
	return (n(d1) * exp((CostOfCarry() - Rate()) * T)) / (U * tmp);
}

//put call parity

//calculating the parity difference 
double EuropeanOption::ParityDifference(double U) const
{
	Validate(U);
	return U * exp((CostOfCarry() - Rate()) * T) - Strike() * exp(-Rate() * T);
}

//building put from call and parity difference
double EuropeanOption::PutFromCall(double C, double U) const
{
	return C - ParityDifference(U);
}

//building call from put and parity difference
double EuropeanOption::CallFromPut(double P, double U) const
{
	return P + ParityDifference(U);
}

//checking the parity satisfaction goes within tolerance 
bool EuropeanOption::SatisfiesParity(double C, double P, double U, double tol) const
{
	const double scale = max({ 1.0, fabs(C), fabs(P) });
	return fabs((C - P) - ParityDifference(U)) <= tol * scale;
}




