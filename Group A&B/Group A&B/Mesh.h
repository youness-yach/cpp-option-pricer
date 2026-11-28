//this code declares the mesh function

//conditional definition
#ifndef MESH_H
#define MESH_H

//including vector and using std
#include <vector>

//declaring mesharray as a vector type taking start, end and steps as arguments
std::vector<double> MeshArray(double start, double end, double h);

//end of condition 
#endif