//the following code declares functions for asset types
//that could be the underlying of the option

//conditional definition
#ifndef AssetType_h
#define AssetType_h

//declaring the asset types using enum
enum class AssetType 
{ 
    Stock, Index, Future, Currency 
};

//declaration of function calculating the cost of carry depending on the asset type
// Cost of carry b for each asset type (generalised Black-Scholes):
//   Stock    : b = r
//   Index    : b = r - q     (q = dividend yield, passed as q_or_rf)
//   Future   : b = 0
//   Currency : b = r - R     (R = foreign rate, passed as q_or_rf)
double Calcb(AssetType type, double r, double q_or_rf = 0.0);

//end of definition
#endif