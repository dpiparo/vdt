/*
 * tan_test.cpp
 *
 *  Created on: Jun 23, 2012
 *      Author: danilopiparo
 */

#ifndef TAN_TEST_CPP_
#define TAN_TEST_CPP_

#include <cassert>
#include <cmath>
#include <limits>
#include "tan.h"
#include "vdtdiag_helper.h"
using namespace vdt;
using namespace vdth;

int main(){

	constexpr uint32_t size=10;

	constexpr double PI = M_PI;
	
	// dp
	double dpvals[size]={0.01, 0.1+PI/4, 0.01+PI/2, 1176.2*PI,0,-PI/7.5,PI/85,-PI/19,PI/10,-0.000001};
	printFuncDiff("tan", (dpdpfunction)refMath::tan,(dpdpfunction)fast_tan,dpvals,size);
	printFuncDiff ("tanv", (dpdpfunctionv) tanv, (dpdpfunctionv) fast_tanv, dpvals, size );
	
	//sp 
	float spvals[size]={0.01, 0.1+PI/4, 0.01+PI/2, 1176.2*PI,PI/7,-PI/7.5,PI/85,-PI/19,PI/10,-0.000001};
	printFuncDiff("tanf", (spspfunction)refMath::tanf,(spspfunction)fast_tanf,spvals,size);
	printFuncDiff ("tanfv", (spspfunctionv) tanfv, (spspfunctionv) fast_tanfv, spvals, size );	

	// Regression checks for subnormal and zero inputs (previously 0/0 -> NaN)
	const float f_min_sub = std::numeric_limits<float>::denorm_min();
	assert(fast_tanf(f_min_sub) == f_min_sub);
	assert(fast_tanf(-f_min_sub) == -f_min_sub);
	assert(fast_tanf(0.f) == 0.f && !std::signbit(fast_tanf(0.f)));
	assert(fast_tanf(-0.f) == 0.f && std::signbit(fast_tanf(-0.f)));
	const double d_min_sub = std::numeric_limits<double>::denorm_min();
	assert(fast_tan(d_min_sub) == d_min_sub);
	assert(fast_tan(-d_min_sub) == -d_min_sub);
	return 0;
}

#endif /* TAN_TEST_CPP_ */
