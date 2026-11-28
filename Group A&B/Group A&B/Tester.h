//the following code defines inline the functions 
//verifying the results computed on the test program
//and falling within a tolerance threshold

//the choice here is small helpers and templates are defined in headers
//which justifies the choice of inline

//conditional definition
#ifndef TEST_H
#define TEST_H

//included libraries
#include <iostream>
#include <string>
#include <cmath>
#include <functional>
#include <stdexcept>
using namespace std;

//namespace used here to avoid names clashes
namespace Test
{

    //checking the values within the tolerance defined
	inline bool CheckValue(const string& label, double computed, double expected, double tol)
	{
		//returning Fail or Pass if the difference btw the computed result
		//and the expected one are below the tolerance defined 
		const bool ok = fabs(computed - expected) <= tol;
		cout << " " << label << ": computed " << computed << ", expected " << expected << (ok ? " PASS\n" : " FAIL\n");
		return ok;
	}

	//calling f throws an invalid argument 
	inline bool Throws(const function<void()>& f)
	{
		//using a try and catch function 
		//returns true if the function gets an error
		//otherwise returns false
		try
		{
			f();
		}
		catch (const invalid_argument&)
		{
			return true;
		}
		return false;
	}

	//report check the label and the tolerance to check 
	//if everything passes or if anything fails
	inline bool Report(const string& label, bool ok)
	{
		cout << " " << label << (ok ? " PASS\n" : " FAIL\n");
		return ok;
	}

}

//end of condition
#endif