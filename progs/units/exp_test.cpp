/*
 * exp_test.cpp
 *
 *  Created on: Jun 23, 2012
 *      Author: danilopiparo
 */

#ifndef EXP_TEST_CPP_
#define EXP_TEST_CPP_

#include <cassert>
#include <cmath>
#include <limits>
#include "exp.h"
#include "vdtdiag_helper.h"
using namespace vdt;
using namespace vdth;

int main(){

	constexpr uint32_t size=10;

	// dp
	double dpvals[size]={-705,-100,-2,-1e-16,0,1e-50,4,10,500,805};
	printFuncDiff("exp", (dpdpfunction)refMath::exp,(dpdpfunction)fast_exp,dpvals,size);
	printFuncDiff ("expv", (dpdpfunctionv) expv, (dpdpfunctionv) fast_expv, dpvals, size );
	
	//sp 
	float spvals[size]={-87.f,-50.f,-2.f,-1e-10f,0.f,1e-10f,4.f,10.f,50.f,95.f};
	printFuncDiff("expf", (spspfunction)refMath::expf,(spspfunction)fast_expf,spvals,size);
	printFuncDiff ("expvf", (spspfunctionv) expfv, (spspfunctionv) fast_expfv, spvals, size );	

	// Regression checks for overflow/underflow/NaN edge cases
	assert(std::isfinite(fast_expf(88.5f)) && fast_expf(88.5f) > 0.f);
	assert(std::isinf(fast_expf(88.72283935546875f)) && fast_expf(88.72283935546875f) > 0.f);
	assert(fast_expf(-163.48399353027344f) == 0.f);
	assert(std::isnan(fast_expf(std::numeric_limits<float>::quiet_NaN())));
	assert(std::isnan(fast_expf(std::numeric_limits<float>::signaling_NaN())));
	assert(fast_exp(-1000.0) == 0.0);
	assert(std::isnan(fast_exp(std::numeric_limits<double>::quiet_NaN())));
	assert(std::isnan(fast_exp(std::numeric_limits<double>::signaling_NaN())));
	return 0;
}

#endif /* EXP_TEST_CPP_ */
