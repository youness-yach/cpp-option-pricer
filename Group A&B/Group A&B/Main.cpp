//The following code test the implement european option 
//pricing functions and uses vectors and matrices 
//as data structures

//In this version: all european and american options have been implemented 
//and their pricing and greek calculations have been implemented 
//being inherited from the base class and having respective functions, and printed 
//using mesh arrays and matrix classes created for the purpose. The results have 
//been validated using testing built in functions in separate classes.

//including implemented header and libraries
//eurpean and american option classes
#include "EuropeanOption.h"
#include "AmericanOption.h"
//building option matrix
#include "OptMatrix.h"
//building mesh array
#include "Mesh.h"
//approximating greeks
#include "ApproxGreek.h"
//testing output validity
#include "Tester.h"
//building a structure of option parameters
#include "OptParams.h"
//for precision
#include <iomanip>
#include <iostream>
#include <vector>
#include <cmath>
#include <string>
//for exception handling
#include <stdexcept>
//to work with functors
#include <functional>

//using namespaces to avoid name clashes
//not used globally so it has zero collision risk
//and it gives immediate clarity to the reader where
//it is used 
//using namespace Test;

//start of main
int main()
{ 
	//try block 
	try
	{
		//defining the precision of the outputs
		cout << fixed << setprecision(6);

		//defining the batches with the respective values of the parameters
		//respecting the structure defined
		//it's a vector holding the batches
		const vector<OptionParams> batches =
		{
			//T, K, sig, r, S, C, P, Asset Type (stock), dividend or foreign rate if any
			{0.25, 65.0, 0.30, 0.08, 60.0, 2.13337,  5.84628, AssetType::Stock, 0.0},
			{1.0, 100.0, 0.2, 0.0, 100.0, 7.96557,  7.96557, AssetType::Stock, 0.0},
			{1.0, 10.0, 0.50, 0.12, 5.0, 0.204058, 4.07326, AssetType::Stock, 0.0},
			{30.0, 100.0, 0.30, 0.08, 100.0, 92.17570,  1.24750, AssetType::Stock, 0.0}
		};

		//initializing a vector of size 4 (4 batches)
		//the would hold the results of the options computations
		std::vector<EuropeanOption> myOption(batches.size());

		//this defines the tolerance 
		const double reftol = 1e-4;
		//pre setting the bool allok as true
		bool allok = true;

		//PART A
		cout << "\n===== Call and put prices, Batches 1 to 4 =====\n";
		
		//this is the loop computes the callprice and putprice 
		for (size_t i = 0; i < batches.size(); ++i)
		{
			//picking each parameter of each batch
			const OptionParams& p = batches[i];
			//initializing the current option parameters (copy)
			//b = r (stocks)
			myOption[i].init(p.T, p.K, p.sig, p.r, p.S, p.type, p.q_or_rf);		

			cout << "Batch " << i + 1 << "\n";
			//checking the values computed and correctnes of results withing the tolerance
			//combining it with the overall status check. allok becomes and stays false if any test fails
			allok = Test::CheckValue("Call price", myOption[i].Price(p.S, OptionType::Call), p.C, reftol) && allok;
			allok = Test::CheckValue("Put price ", myOption[i].Price(p.S, OptionType::Put), p.P, reftol) && allok;
		}

		cout << "\n===== Put-call parity =====\n";

		//this loop tests the put call parity
		for (size_t i = 0; i < batches.size(); ++i)
		{
			//looping over each parameter of each batch
			const OptionParams& p = batches[i];
			//computing both call and put prices and assigning value to a const variable
			const double Cprice = myOption[i].Price(p.S, OptionType::Call);
			const double Pprice = myOption[i].Price(p.S, OptionType::Put);

			cout << "Batch " << i + 1 << "\n";
			//like previously, checking each value of the put call parity by using both the computed 
			//prices and the expected prices, then calling report to check if the difference stays within
			//tolerance and satisfies parity. This goes with the overall check allok. 
			allok = Test::CheckValue("Put from given call", myOption[i].PutFromCall(p.C, p.S), p.P, reftol) && allok;
			allok = Test::CheckValue("Call from given put", myOption[i].CallFromPut(p.P, p.S), p.C, reftol) && allok;
			allok = Test::CheckValue("Put from computed call", myOption[i].PutFromCall(Cprice, p.S), Pprice, 1e-9) && allok;
			allok = Test::CheckValue("Call from computed put", myOption[i].CallFromPut(Pprice, p.S), Cprice, 1e-9) && allok;
			allok = Test::Report("Computed (C, P) satisfy parity", myOption[i].SatisfiesParity(Cprice, Pprice, p.S)) && allok;
		}

		cout << "Parity must also reject a wrong pair\n";
		//testing the rejection of a wrong pair not satisfying the parity 
		allok = Test::Report("Call off by 0.01 is rejected", !myOption[0].SatisfiesParity(myOption[0].Price(60.0, OptionType::Call) + 0.01, myOption[0].Price(60.0, OptionType::Put), 60.0)) && allok;

		//testing other underlying (previously we were considering stocks)
		cout << "\n===== Other underlyings (parity must hold for any b) =====\n";

		//testing other underlyings
		//b = 0 for a futures option
		EuropeanOption fut;
		//initializing
		fut.init(0.75, 19.0, 0.28, 0.10, 20.0, AssetType::Future);
		//testing parity satisfaction
		bool futOk = fut.SatisfiesParity(fut.Price(fut.Spot(), OptionType::Call), fut.Price(fut.Spot(), OptionType::Put), fut.Spot());

		//if index with dividend yield b = r - q
		const double q = 0.05;
		EuropeanOption idx;
		idx.init(0.41667, 50.0, 0.20, 0.10, 50.0, AssetType::Index, q);
		bool idxOk = idx.SatisfiesParity(idx.Price(idx.Spot(), OptionType::Call), idx.Price(idx.Spot(), OptionType::Put), idx.Spot());

		//for currency with foreign rate R so b = r - R
		const double R = 0.08;
		EuropeanOption fx;
		fx.init(0.5, 1.60, 0.12, 0.06, 1.56, AssetType::Currency, R);
		bool fxOk = fx.SatisfiesParity(fx.Price(fx.Spot(), OptionType::Call), fx.Price(fx.Spot(), OptionType::Put), fx.Spot());

		//testing if all option types pass
		cout << "  Future   (b = 0):     " << (futOk ? "PASS" : "FAIL") << "\n";
		cout << "  Index    (b = r - q): " << (idxOk ? "PASS" : "FAIL") << "\n";
		cout << "  Currency (b = r - R): " << (fxOk ? "PASS" : "FAIL") << "\n\n";

		//using the futures option in this application
		cout << "\n===== Prices over a mesh of S =====\n";

		//creating a vector and calling a mess array 
		//going from 10 to 50 with a step of 1 
		vector<double> S = MeshArray(10.0, 50.0, 1.0);

		//initiliazing the option
		EuropeanOption opt;
		opt.init(10.0, 30.0, 0.28, 0.10, 20.0, AssetType::Future);

		//creating two vectors and reserving the proper size for each
		//same size of S as we will loop over the prices
		vector<double> callPrices, putPrices;
		callPrices.reserve(S.size());
		putPrices.reserve(S.size());

		//using bool types for checking if call is increasing,
		//put is decreasing and parity is satisfied (all true now)
		bool callUp = true, putDown = true, parityAll = true;

		//printing the headers of the matrix
		cout << setw(8) << "S" << setw(12) << "Call" << setw(12) << "Put" << "\n";

		//looping over all the meshes to compute the
		//different call and put prices
		for (size_t i = 0; i < S.size(); ++i)
		{
			//assigning put and call prices for each spot value
			double cpx = opt.Price(S[i], OptionType::Call);
			double ppx = opt.Price(S[i], OptionType::Put);
			//ushing back the values computed to the vector 
			callPrices.push_back(cpx);
			putPrices.push_back(ppx);

			//printing the values computed 
			cout << setw(8) << S[i] << setw(12) << callPrices[i] << setw(12) << putPrices[i] << "\n";

			//checking if call is increasing, callUp become false if not 
			if (i > 0 && callPrices[i] < callPrices[i - 1])
			{
				callUp = false;
			}
			//checking put price decreasing the same way
			if (i > 0 && putPrices[i] > putPrices[i - 1])
			{
				putDown = false;
			}
			//checking parity satisfaction the same way
			if (!opt.SatisfiesParity(callPrices[i], putPrices[i], S[i]))
			{
				parityAll = false;
			}
		}

		cout << "\n";
		//calling report to verify all conditions with overall status check 
		allok = Test::Report("Call price never decreases as S rises", callUp) && allok;
		allok = Test::Report("Put price never increases as S rises", putDown) && allok;
		allok = Test::Report("Parity holds at every mesh point", parityAll) && allok;

		//calling matrix defined in header
		Matrix paramMtx;

		//looping of the batches 
		for (const OptionParams& p : batches)
		{
			//should be 6 slots vector per row in the matrix
			//consider all batches are stock options (so b = r)
			vector<double> row(Col(Params::Count));
			//each rows's parameter gets assigned it's proper value from the batch
			row[Col(Params::T)] = p.T;
			row[Col(Params::K)] = p.K;
			row[Col(Params::sig)] = p.sig;
			row[Col(Params::r)] = p.r;
			row[Col(Params::b)] = Calcb(p.type, p.r, p.q_or_rf);
			row[Col(Params::S)] = p.S;
			//pushing back in the matrix the row built
			paramMtx.push_back(row);
		}

		cout << "\n===== Matrix of option parameters =====\n";

		//building the header of the matrix
		cout << setw(11) << "T" << setw(11) << "K" << setw(11) << "sig" << setw(11) << "r" << setw(11) << "b" << setw(11) << "S" << "\n";

		//looping of the values of the input matrix parameters 
		for (size_t i = 0; i < paramMtx.size(); ++i)
		{
			for (size_t j = 0; j < paramMtx[i].size(); ++j)
			{
				//printing each value
				cout << setw(11) << paramMtx[i][j];
			}
			cout << "\n";
		}

		cout << "\n===== Matrix of option prices =====\n";

		//building prices from the input matrix 
		Matrix prices = PriceMatrix(paramMtx);

		//building the header of the matrix
		cout << setw(8) << "Row" << setw(12) << "Call" << setw(12) << "Put" << "\n";

		//lopoping over the built prices 
		for (size_t i = 0; i < prices.size(); ++i)
		{
			//printing each value including the row number
			cout << setw(8) << i << setw(12) << prices[i][0] << setw(12) << prices[i][1] << "\n";
		}
		
		cout << "\n";
		//to define the row number properly
		int r = 0;

		//looping over all prices values to check validity
		for (size_t i = 0; i < prices.size(); ++i)
		{
			++r;
			allok = Test::CheckValue("Row " + to_string(r) + " call", prices[i][0], batches[i].C, reftol) && allok;
			++r;
			allok = Test::CheckValue("Row " + to_string(r) + " put ", prices[i][1], batches[i].P, reftol) && allok;
		}

		cout << "\n===== Sweeps of one parameter (base: Batch 1) =====\n";

		//this part uses batch 1 and make one element vary 
		//(the parameters picked here are volatility, time to expiry, strike)

		//building the base vector where the values will be pushed
		vector<double> base = paramMtx[0];

		//building the mesh arrays as vectors with of the same 
		//parameter each with varying values
		vector<double> sigs = MeshArray(0.1, 0.5, 0.1);
		vector<double> Ts = MeshArray(1, 5, 0.5);
		vector<double> Ks = MeshArray(60, 70, 0.5);

		//building the matrix of parameters for each varying parameter
		//by calling SweepParam function from OptMatrix header
		Matrix sigRows = SweepParam(base, Params::sig, sigs);
		Matrix TRows = SweepParam(base, Params::T, Ts);
		Matrix KRows = SweepParam(base, Params::K, Ks);

		//building the matrix of varying prices for each varying parameter
		//by calling PriceMatrix function from OptMatrix header
		Matrix sigPrices = PriceMatrix(sigRows);
		Matrix TPrices = PriceMatrix(TRows);
		Matrix KPrices = PriceMatrix(KRows);

		//printing the results by calling the global function
		PrintSweep("sig", Params::sig, sigRows, sigPrices);
		PrintSweep("T", Params::T, TRows, TPrices);
		PrintSweep("K", Params::K, KRows, KPrices);

		//chacking the results overal, including monotonicity here
		allok = Test::Report("sig: call increases", IsMonotone(sigPrices, 0, true)) && allok;
		allok = Test::CheckValue("sig = 0.3 call", sigPrices[2][0], batches[0].C, reftol) && allok;

		cout << "\n===== Error handling: matrix rows =====\n";
		
		//this part test error handling

		//building a first bad matrix
		Matrix bad = paramMtx;

		//including an invalid volatility in row 2
		bad[2][Col(Params::sig)] = 0.0;

		//assuming not caught before actually trying
		bool caught = false;

		//try block
		try 
		{ 
			//trying to build the price matrix
			PriceMatrix(bad); 
		}
		//catch block
		catch (const invalid_argument& e) 
		{ 
			//if the code gets to here meaning the error got caught
			//so getting caught to true 
			caught = true; 
			//printing the error message
			cout << " Caught: " << e.what() << "\n"; 
		}
		//checking validity
		allok = Test::Report("Invalid volatility in row 2 is rejected", caught) && allok;

		//building a second bad matrix
		Matrix bad2 = paramMtx;

		//with row 1 now having 5 values
		bad2[1].pop_back();	

		//assuming not caught before trying
		caught = false;

		//try block
		try 
		{ 
			//trying the build price matrix
			PriceMatrix(bad2); 
		}
		//catch block
		catch (const invalid_argument& e) 
		{ 
			//if error caught, bool become true
			caught = true; 
			//printing error message
			cout << " Caught: " << e.what() << "\n"; 
		}

		//checking the results running report, if error handling works properly
		allok = Test::Report("Row of the wrong length is rejected", caught) && allok;
		allok = Test::Report("Sweep on a base row of the wrong length is rejected", Test::Throws([&] { SweepParam(vector<double>(4), Params::sig, sigs); })) && allok;

		cout << "\n===== Constructors, volatility, toggle =====\n";

		//this block test other functionalities

		//testing if option the function as a put works 
		EuropeanOption asPut(OptionType::Put);
		allok = Test::Report("String constructor 'p' builds a put", asPut.OptType() == OptionType::Put) && allok;
		
		//testing is volatility 0 works
		EuropeanOption zeroVol;
		//initializing with volatility 0.0
		zeroVol.init(1.0, 100.0, 0.0, 0.05, 100.0);
		allok = Test::Report("sig = 0 is rejected", Test::Throws([&] { zeroVol.Price(100.0, OptionType::Call); })) && allok;

		//testing if toggle works
		zeroVol.toggle();
		allok = Test::Report("toggle switches C to P", zeroVol.OptType() == OptionType::Put) && allok;

		
		//GREEKS PART

		cout << "\n===== Checking Delta values and Implementing Gamma =====\n";

		//initilizing the option with future as underlying
		EuropeanOption o_greek;
		o_greek.init(0.5, 100.0, 0.36, 0.1, 105.00, AssetType::Future);

		//checking values of delta computed versus given ones
		allok = Test::CheckValue("Testing the call delta expectation", o_greek.Delta(o_greek.Spot(), OptionType::Call), 0.5946, reftol) && allok;
		allok = Test::CheckValue("Testing the put delta expectation", o_greek.Delta(o_greek.Spot(), OptionType::Put), -0.3566, reftol) && allok;

		//calculating and printing the gamma
		double gamma = o_greek.Gamma(o_greek.Spot());
		cout << "Checking Gamma's value: " << gamma << endl;
		//testing gamma rejection and error handling
		allok = Test::Report("Gamma with spot = 0 is rejected", Test::Throws([&] { o_greek.Gamma(0.0); })) && allok;


		cout << "\n===== Calling Delta for multiple S values =====\n";

		//commented out to avoid redefinitions, creates compilation error
		//vector<double> S = MeshArray(10.0, 50.0, 1.0);

		//building vectors to hold delta values and reserving 
		vector<double> Cdelta, Pdelta;
		Cdelta.reserve(S.size());
		Pdelta.reserve(S.size());

		//matrix column names
		cout << setw(8) << "S" << setw(12) << "Call" << setw(12) << "Put" << setw(12) << "Verification" << "\n";

		//looping over the option rows and calculating the deltas 
		for (size_t i = 0; i < S.size(); ++i)
		{
			//for call delta
			Cdelta.push_back(o_greek.Delta(S[i], OptionType::Call));
			//for put delta
			Pdelta.push_back(o_greek.Delta(S[i], OptionType::Put));

			//printing results 
			cout << setw(8) << S[i] << setw(12) << Cdelta[i] << setw(12) << Pdelta[i] << setw(12) << abs(Cdelta[i]) + abs(Pdelta[i]) << "\n";
		}

		//the following section can print Gamma or Delta 
		//depending on the choice
		cout << "\n===== Delta or Gamma Matrix =====\n";

		//the chosen greek is the one calculated
		//pick Greek::Delta or Gamma
		Greek chosenGrk = Greek::Gamma;
		//building the matrix 
		Matrix grk = GreekMatrix(paramMtx, chosenGrk);

		//text label used only for printing
		const string grkName = (chosenGrk == Greek::Gamma) ? "Gamma" : "Delta";

		//building the header of the matrix
		cout << setw(8) << "Row" << setw(9) << "Call " << grkName << setw(8) << "Put " << grkName << "\n";

		//lopoping over the built prices 
		for (size_t i = 0; i < grk.size(); ++i)
		{
			//printing each value including the row number
			cout << setw(8) << i << setw(12) << grk[i][0] << setw(15) << grk[i][1] << "\n";
		}

		cout << "\n===== Delta and Gamma Approximation =====\n";

		cout << "\n==> Checking Delta values and Implementing Gamma:\n";

		//the smaller the h the more accurate the approximation
		//here, creating a mesh array to test multiple values of h
		vector <double> h = MeshArray(0.05, 1, 0.05);
		//commented out as reused and need to avoid redefinition
		//EuropeanOption o_greek;
		//o_greek.init(0.5, 100.0, 0.36, 0.1, 105.00, AssetType::Future);

		//building the header of the matrix
		cout << "h val" << setw(15) << "Call Delta " << setw(15) << "Put Delta " << setw(15) << "Call Gamma " << setw(15) << "Put Gamma " << "\n";

		//looping over the h values 
		for (size_t i = 0; i < h.size(); ++i)
		{
			//printing each value including the row number
			//approximating gamma values and delta values using finite difference 
			cout << h[i] << setw(12) << o_greek.DeltaFiniteDif(o_greek.Spot(), h[i], OptionType::Call) << setw(12) << o_greek.DeltaFiniteDif(o_greek.Spot(), h[i], OptionType::Put) << setw(12) << o_greek.GammaFiniteDif(o_greek.Spot(), h[i], OptionType::Call) << setw(15) << o_greek.GammaFiniteDif(o_greek.Spot(), h[i], OptionType::Put) << "\n";
		}

		cout << "\n==> Calling Delta for multiple S values =====\n";

		//avoiding redefinition
		//vector<double> Cdelta, Pdelta;
		//clearing the existing vector and reusing them 
		Cdelta.clear(); 
		Pdelta.clear();
		Cdelta.reserve(S.size());
		Pdelta.reserve(S.size());

		//redefining the h (new name so it's not confused with mesh array h
		double h_val = 0.05;

		//column titles
		cout << setw(8) << "S" << setw(12) << "Call" << setw(8) << "Put" << setw(15) << "Verification" << "\n";

		//looping over as previouslw to build the matrix of delta 
		//using finite difference approximation
		for (size_t i = 0; i < S.size(); ++i)
		{
			//for call
			Cdelta.push_back(o_greek.DeltaFiniteDif(S[i], h_val, OptionType::Call));
			//for put
			Pdelta.push_back(o_greek.DeltaFiniteDif(S[i], h_val, OptionType::Put));

			//printing the matrix
			cout << setw(8) << S[i] << setw(12) << Cdelta[i] << setw(12) << Pdelta[i] << setw(12) << abs(Cdelta[i]) + abs(Pdelta[i]) << "\n";
		}


		//AMERICAN OPTIONS

		cout << "\n===== American Option testing =====\n";

		//initializing an american option
		AmericanOption Am_o;
		Am_o.init(100, 0.1, 0.1, 110, 0.02);
		//printing its call and put values for a 110 spot 
		cout << "American Option call price: " << Am_o.Price(110, OptionType::Call) << endl;
		cout << "American Option put price: "  << Am_o.Price(110,OptionType::Put) << endl;
		allok = Test::CheckValue("American call (Part B)", Am_o.Price(110, OptionType::Call), 18.5035, reftol) && allok;
		allok = Test::CheckValue("American put (Part B)", Am_o.Price(110, OptionType::Put), 3.03106, reftol) && allok;

		//new: American options now validate their input, so a bad spot must throw
		allok = Test::Report("American price with spot = -1 is rejected", Test::Throws([&] { Am_o.Price(-1.0, OptionType::Call); })) && allok;

		cout << "\n===== Pricing American Options for multiple S values =====\n";

		//building vectors for call and put price and reserving
		vector<double> Cam, Pam;
		Cam.reserve(S.size());
		Pam.reserve(S.size());

		//column titles
		cout << setw(8) << "S" << setw(15) << "Amer. Call" << setw(17) << "Amer. Put" << "\n";

		//looping over the values of the underlying for 10 to 50 with step of 1
		for (size_t i = 0; i < S.size(); ++i)
		{
			//pushing in the vector american option prices for calls
			Cam.push_back(Am_o.Price(S[i], OptionType::Call));
			//pushing in the vector american put prices
			Pam.push_back(Am_o.Price(S[i], OptionType::Put));

			//printing values
			cout << setw(8) << S[i] << setw(12) << Cam[i] << setw(24) << Pam[i] << "\n";
		}


		cout << "\n===== Pricing American Options Matrix with Volatility sweeping =====\n";

		//american opt matrix
		//calling matrix defined in header
		vector<double> Ambase = { 100.0, 0.1, 0.1, 0.02, 110.0 };

		//building the mesh arrays as vectors with of the same 
		//parameter each with varying values
		vector<double> Amsigs = MeshArray(0.1, 0.5, 0.1);

		//building the matrix of parameters for each varying parameter
		//by calling SweepParam function from OptMatrix header
		Matrix AmsigRows = SweepParam(Ambase, AmParams::sig, Amsigs);

		//building the matrix of varying prices for each varying parameter
		//by calling PriceMatrix function from OptMatrix header
		Matrix AmsigPrices = AmPriceMatrix(AmsigRows);

		//printing the results by calling the global function
		PrintSweep("sig", AmParams::sig, AmsigRows, AmsigPrices);


		//this is an overall check so we know everthing passes
		cout << "\n" << (allok ? "ALL CHECKS PASSED" : "SOME CHECKS FAILED") << "\n";
		//and return 0 if all good, otherwise 1
		return allok ? 0 : 1;
	}
	//catch block
	catch (const exception& e)
	{
		//if any error gets caught, the error message is printed
		std::cout << "\nERROR: " << e.what() << "\n";
		//1 is returned
		return 1;
	}

	//end of main we return 0
	return 0;
}//end of main 
