//the following code defines the functions declared in the Option header

#include "OptionBaseClass.h"
#include <cmath>
#include <stdexcept>

//default values: a stock call
Option::Option()
	: r(0.05), sig(0.2), K(110.0), b(0.05), S(100.0), optType(OptionType::Call), unam("")
{
}

//option of the given type, other values default
Option::Option(OptionType type) : Option()
{
	optType = type;
}

void Option::toggle()
{
	optType = (optType == OptionType::Call) ? OptionType::Put : OptionType::Call;
}

//price with the option's own type
double Option::Price(double U) const
{
	return Price(U, optType);
}

//stores the shared parameters
void Option::SetCommon(double K_val, double sig_val, double r_val, double S_val, double b_val)
{
	K = K_val;
	sig = sig_val;
	r = r_val;
	S = S_val;
	b = b_val;
}

//stores the shared parameters, b depends on the asset type
void Option::SetCommon(double K_val, double sig_val, double r_val, double S_val, AssetType type, double q_or_rf)
{
	SetCommon(K_val, sig_val, r_val, S_val, Calcb(type, r_val, q_or_rf));
}

//checks the shared data; the written !(x > 0) form also rejects NaN
void Option::ValidateCommon(double U) const
{
	if (!(K > 0.0))
	{
		throw std::invalid_argument("Option: strike K must be > 0");
	}
	if (!(sig > 0.0))
	{
		throw std::invalid_argument("Option: volatility sig must be > 0");
	}
	if (!(U > 0.0))
	{
		throw std::invalid_argument("Option: spot price must be > 0");
	}
	if (!std::isfinite(r))
	{
		throw std::invalid_argument("Option: interest rate r must be finite");
	}
	if (!std::isfinite(b))
	{
		throw std::invalid_argument("Option: cost of carry b must be finite");
	}
}