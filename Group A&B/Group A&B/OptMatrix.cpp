//this code defines the functions declared in the optmatrix header

//including header and proper libraries
#include "OptMatrix.h"
#include "OptType.h"
#include <stdexcept>
#include <string>
//using std namespace
using namespace std;

//this function builds the row from the options parameters 
EuropeanOption OptionFromRow(const vector<double>& row)
{
	//the expected length of the row (6 expected parameters to take in)
	const size_t expected = Col(Params::Count);

	//checking the row length first
	//if mismatch, throws an error
	if (row.size() != expected)
	{
		throw invalid_argument("expected " + to_string(expected) + " parameters but got " + to_string(row.size()));
	}

	//initiliazing the option
	EuropeanOption opt;
	//building the option with 6 arguments (row length is 6)
	//using the indexing built with the column parameter name as index 
	opt.init(row[Col(Params::T)], row[Col(Params::K)], row[Col(Params::sig)], row[Col(Params::r)], row[Col(Params::S)], row[Col(Params::b)]);

	//returning opt using copy construtor 
	return opt;
}

//this function builds the row from the options parameters 
AmericanOption AmOptionFromRow(const vector<double>& row)
{
	//the expected length of the row (6 expected parameters to take in)
	const size_t expected = Col(AmParams::Count);

	//checking the row length first
	//if mismatch, throws an error
	if (row.size() != expected)
	{
		throw invalid_argument("expected " + to_string(expected) + " parameters but got " + to_string(row.size()));
	}

	//initiliazing the option
	AmericanOption opt;
	//building the option with 6 arguments (row length is 6)
	//using the indexing built with the column parameter name as index 
	opt.init(row[Col(AmParams::K)], row[Col(AmParams::sig)], row[Col(AmParams::r)], row[Col(AmParams::S)], row[Col(AmParams::b)]);

	//returning opt using copy construtor 
	return opt;
}

//function returning the matrix of prices by taking parameters
//argument taken as read only const
Matrix PriceMatrix(const Matrix& params)
{
	//building the matrix of prices and reserving the 6 slots per row
	Matrix prices;
	prices.reserve(params.size());

	//looping over the rows to build the call and put prices 
	for (size_t i = 0; i < params.size(); ++i)
	{
		//try and catch blocks for error handling
		try
		{
			//calling the option from row function 
			//to build the option from the parameters
			const EuropeanOption opt = OptionFromRow(params[i]);
			//pushing back the calculated prices in the price matrix
			prices.push_back({ opt.Price(opt.Spot(), OptionType::Call), opt.Price(opt.Spot(), OptionType::Put)});
		}
		catch (const invalid_argument& e)
		{
			//throwing error if caught 
			throw invalid_argument("Row " + to_string(i) + ": " + e.what());
		}
	}

	//return the price matrix
	return prices;
}

//function returning the matrix of prices by taking parameters
//argument taken as read only const (here for american options 
Matrix AmPriceMatrix(const Matrix & params)
{
	//building the matrix of prices and reserving the 6 slots per row
	Matrix prices;
	prices.reserve(params.size());

	//looping over the rows to build the call and put prices 
	for (size_t i = 0; i < params.size(); ++i)
	{
		//try and catch blocks for error handling
		try
		{
			//calling the option from row function 
			//to build the option from the parameters
			const AmericanOption opt = AmOptionFromRow(params[i]);
			//pushing back the calculated prices in the price matrix
			prices.push_back({ opt.Price(opt.Spot(), OptionType::Call), opt.Price(opt.Spot(), OptionType::Put) });
		}
		catch (const invalid_argument& e)
		{
			//throwing error if caught 
			throw invalid_argument("Row " + to_string(i) + ": " + e.what());
		}
	}

	//return the price matrix
	return prices;
}

//
Matrix GreekMatrix(const Matrix& params, Greek greek)
{
	//building the matrix of either delta or gamma and reserving the 6 slots per row
	Matrix grk;
	grk.reserve(params.size());

	//looping over the rows to build the call and put greeks 
	for (size_t i = 0; i < params.size(); ++i)
	{
		//try and catch blocks for error handling
		try
		{
			//calling the option from row function 
			//to build the option from the parameters
			const EuropeanOption opt = OptionFromRow(params[i]);
			//pushing back the calculated prices in the price matrix
			if (greek == Greek::Delta)
			{
				grk.push_back({ opt.Delta(opt.Spot(), OptionType::Call), opt.Delta(opt.Spot(), OptionType::Put)});
			}
			else if (greek == Greek::Gamma)
			{
				grk.push_back({ opt.Gamma(opt.Spot()), opt.Gamma(opt.Spot()) });
			}
			else
			{
				throw invalid_argument("Unknown Greek requested");
			}

		}
		catch (const invalid_argument& e)
		{
			//throwing error if caught 
			throw invalid_argument("Row " + to_string(i) + ": " + e.what());
		}
	}

	//return the price matrix
	return grk;
}


//verification
//true if column 'col' never decreases (increasing = true) or never increases (false)
//checking monotonicity as a rule preventing arbitrage
bool IsMonotone(const Matrix& m, size_t col, bool increasing)
{
	//looping over the values of the matrix to verify monotonicity
	for (size_t i = 1; i < m.size(); ++i)
	{
		if (increasing ? m[i][col] < m[i - 1][col] : m[i][col] > m[i - 1][col])
		{
			return false;
		}
	}
	return true;
}

