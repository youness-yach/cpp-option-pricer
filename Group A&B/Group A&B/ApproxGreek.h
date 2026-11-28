//this code is for using the option base class to derive different option
//types using inheritance and pure virtual function for 
//individual derived option pricing 
//best for flexibility if different option types inside a portfolio

//conditional definition
#ifndef APPROXGREEK_H
#define APPROXGREEK_H

//included library and namespace used
#include <string>
#include <stdexcept>
#include "OptType.h"
using namespace std;

//start of class
class ApproxGreek
{
//members function public
public:
    //virtual destructor to properly clean the memory
	virtual ~ApproxGreek() = default;

    //each derived option implement its own pricing method (gets overriden)
    virtual double CallPrice(double U) const = 0;
    virtual double PutPrice(double U) const = 0;

    //calling the right pricing method depending on the type of option call or put
	double Price(double U, OptionType type) const
    {
        if (type == OptionType::Call)
        {
            return CallPrice(U);
        }
        if (type == OptionType::Put)
        {
            return PutPrice(U);
        }
        //thorwing an error if input does not match
        throw invalid_argument("Option type must be C or P");
    }

    //degining the delta using finite difference method and considering the type
    //so one function handles both puts and calls
    double DeltaFiniteDif(double U, double h, OptionType type) const
    {
        //returning the result of the formula 
        return (Price(U + h, type) - Price(U - h, type)) / (2.0 * h);
    }

    //degining the gamma using finite difference method and considering the type
    //so one function handles both puts and calls
    double GammaFiniteDif(double U, double h, OptionType type) const
    {
        //returning the result of the formula 
        return (Price(U + h, type) - (2.0 * Price(U, type)) + Price(U - h, type)) / (h * h);
    }

}; //end of class

//end of condition
#endif