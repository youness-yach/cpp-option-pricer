//the following code defines the body of the function
//declared in the Asset Type header

//including header and proper library
#include "AssetType.h"
#include <stdexcept>

//the following function returns a diferent value of b
//depending on the asset type. It also takes the interest rate
//and the dividend/foreign rate as arguments setting them to 0 as default
double Calcb(AssetType type, double r, double q_or_rf)
{
    //using swtich depending on the asset 
    //each asset is a different case; 
    //each asset is a type and the switch
    //happens depending on the type
    switch (type)
    {
    case AssetType::Stock:
        //Non-dividend paying underlying stock
        return r;            
    case AssetType::Index:
        //q = dividend yield for index
        return r - q_or_rf;  
    case AssetType::Future:
        //Black-76 - future do not incur any cost of carry
        return 0.0;          
    case AssetType::Currency:
        //rf = foreign rate, incured when currency as underlying
        return r - q_or_rf;  
    }

    //if none of the cases match the input type, it throws an error
    throw std::invalid_argument("Calculate Cost Of Carry: unknown asset type");
}