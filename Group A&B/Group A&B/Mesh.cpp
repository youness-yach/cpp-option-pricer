//the following code define the body of the mesh header declarations

//including the header and proper libraries 
#include "Mesh.h"
#include <cmath>
#include <vector>
#include <stdexcept>
using namespace std;


//defining the messarray function
vector<double> MeshArray(double start, double end, double h)
{
	//checking if arguments are finite 
	if (!isfinite(start) || !isfinite(end) || !isfinite(h))
	{
		throw invalid_argument("MeshArray: start, end and h must be finite");
	}
	//checking if steps taken are higher than 0
	if (!(h > 0.0))
	{
		throw invalid_argument("MeshArray: mesh size h must be > 0");
	}
	//checking if end had a higher value than start
	if (end < start)
	{
		throw invalid_argument("MeshArray: end must not be smaller than start");
	}

	//small tolerance to accept floating point errors
	//number of steps fitting in start to end
	//using static_cast to convert n to a long 
	const long n = static_cast<long>(floor((end - start) / h + 1e-9));

	//creating the actual mesh as a vector of doubles
	vector<double> mesh;
	//reserving the size (memory)
	mesh.reserve(static_cast<size_t>(n) + 1);

	//looping over n 
	for (long i = 0; i <= n; i += 1)
	{
		//pushing back the values of the mesh in the vector
		mesh.push_back(start + i * h);
	}

	//returning the mesh
	return mesh;
}