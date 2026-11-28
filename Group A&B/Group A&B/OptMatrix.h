//this code declares the matrix functions from building one
//to using one for computation purposes

//the choice here regarding inlines is to avoid recompilation
//errors and the template choice allows for a more flexible choice
//to work with multiple types and ease the possiblity of adding new ones

//conditional definition
#ifndef OPTMATRIX_H
#define OPTMATRIX_H

//including header proper libraries 
//imports standard c++ version of c
#include <cstddef>
#include <vector>
#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include "EuropeanOption.h"
#include "AmericanOption.h"
using namespace std;

//defining the column order using enum
//to keep the names scoped inside Params
enum class Params : size_t
{
	T, K, sig, r, b, S, Count
};

enum class AmParams : size_t
{
	K, sig, r, b, S, Count
};

//defining inline the function to convert a name to a column index
inline size_t Col(Params p)
{
	return static_cast<size_t>(p);
}

inline size_t Col(AmParams p)
{
	return static_cast<size_t>(p);
}

//declaring option from row defined in cpp 
//taking the row as argument
EuropeanOption OptionFromRow(const vector<double>& row);
AmericanOption AmOptionFromRow(const vector<double>& row);

//assigning a name to the actual matrix signature
using Matrix = vector<vector<double>>;

//declaring the price matrix function taking the input matrix with parameters
Matrix PriceMatrix(const Matrix& params);
Matrix AmPriceMatrix(const Matrix& params);

//the sensitivities the matrix pricer can compute
enum class Greek 
{ 
	Delta, 
	Gamma 
};

//choosing between printing a delta or a gamma matrix
Matrix GreekMatrix(const Matrix& params, Greek greek);

//verification function
bool IsMonotone(const Matrix& m, size_t col, bool increasing);

//declaring the sweepparam function taking the base row, parameter and values as arguments 
//it build the matrix of parameters 
//using template to can adapt to both option types american and european
template <typename ParamEnum>
//this function build the matrix of parameters making one parameter vary (Params p taken as argument)
Matrix SweepParam(const vector<double>& baseRow, ParamEnum p, const vector<double>& values)
{
	//chcking if the size of the row is the expected length (6 parameters)
	if (baseRow.size() != Col(ParamEnum::Count))
	{
		//throwing error is mismatch
		throw invalid_argument("SweepParameter: base row must have " + to_string(Col(ParamEnum::Count)) + " values but has " + to_string(baseRow.size()));
	}

	//building the matrix of rows and reserving the size 
	Matrix rows;
	rows.reserve(values.size());

	//looping over the values of parameters to build actual matrix
	for (double v : values)
	{
		//using the base vector as row of values of parameters
		vector<double> row = baseRow;
		//assigning the value of the paramater
		row[Col(p)] = v;
		//pushing the row in the matrix
		//each row has the tweak of the proper parameter that varies
		rows.push_back(row);
	}

	//returning the matrix completed 
	return rows;
}

//using template to can adapt to both option types american and european
template <typename ParamEnum>
//printing the matrix properly by taking as arguments the input and output matrices
//as well as the name and the tweaked parameter
void PrintSweep(const string& name, ParamEnum p, const Matrix& rows, const Matrix& prices)
{
	//printing the headers
	cout << setw(8) << name << setw(12) << "Call" << setw(12) << "Put" << "\n";
	for (size_t i = 0; i < prices.size(); ++i)
	{
		//looping over the values of the parameter and the computed prices to print
		//below the headers
		cout << setw(8) << rows[i][Col(p)] << setw(12) << prices[i][0] << setw(12) << prices[i][1] << "\n";
	}
	cout << "\n";
}

//end of condition
#endif