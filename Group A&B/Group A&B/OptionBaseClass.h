//the following code defines the base class for both american
//and european options that share most of the parameters 
//except the time to expiry defined in the european option class

//note regarding S that might confuse
//S is used in the initialization and U in the function 
//is just a variable that gets the S value or other desired values check the main

//conditional definition
#ifndef OPTION_H
#define OPTION_H

//including the libraries and headers used here (centralized)
#include <string>
#include "OptType.h"
#include "AssetType.h"
#include "ApproxGreek.h"

//abstract class: CallPrice and PutPrice are still pure virtual
//and are implemented by each derived option
class Option : public ApproxGreek
{
private:
	double r;			//Interest rate
	double sig;			//Volatility
	double K;			//Strike price
	double b;			//Cost of carry
	double S;			//Spot / Underlying set by init

	OptionType optType;	//Call or put
	std::string unam;	//Name of underlying asset


public:
	//constructor
	Option();
	//Create option type (explicit is used to stop a stray value
	//to be converted silently into an option)
	explicit Option(OptionType type);
	//copy constructor
	Option(const Option& o2) = default;
	//assignment operator
	Option& operator = (const Option& o2) = default;
	//destructor
	virtual ~Option() = default;

	//stores the parameters shared by every option
	void SetCommon(double K_val, double sig_val, double r_val, double S_val, double b_val);
	//same, with b adapted to the asset type
	void SetCommon(double K_val, double sig_val, double r_val, double S_val, AssetType type, double q_or_rf = 0.0);

	//validates the shared data and the spot U (throws std::invalid_argument)
	void ValidateCommon(double U) const;

	//read access to the shared data (the data itself is private)
	double Rate() const { return r; }			//interest rate
	double Volatility() const { return sig; }
	double Strike() const { return K; }
	double CostOfCarry() const { return b; }
	double Spot() const { return S; }			//spot stored by init
	OptionType OptType() const { return optType; }

	//change option type (call <-> put)
	void toggle();

	//the base class's Price(U, type) stays visible next to Price(U)
	using ApproxGreek::Price;
	//price using the option's own type
	double Price(double U) const;

};

#endif