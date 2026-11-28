//the following code declares the structure of the option 
//type to define call and put types and avoiding
//misassignment types issues 

//condition definition
#ifndef OPTION_TYPE_H
#define OPTION_TYPE_H

//the two kinds of plain option; a wrong value is now a compile error
enum class OptionType 
{ 
	Call, 
	Put 
};

//end of condition
#endif