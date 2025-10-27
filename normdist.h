
/** Coefficients in rational approximations. 
 * needed for norminv()
 */
static const double a[] =
{
	-3.969683028665376e+01,
	 2.209460984245205e+02,
	-2.759285104469687e+02,
	 1.383577518672690e+02,
	-3.066479806614716e+01,
	 2.506628277459239e+00
};

static const double b[] =
{
	-5.447609879822406e+01,
	 1.615858368580409e+02,
	-1.556989798598866e+02,
	 6.680131188771972e+01,
	-1.328068155288572e+01
};

static const double c[] =
{
	-7.784894002430293e-03,
	-3.223964580411365e-01,
	-2.400758277161838e+00,
	-2.549732539343734e+00,
	 4.374664141464968e+00,
	 2.938163982698783e+00
};

static const double d[] =
{
	7.784695709041462e-03,
	3.224671290700398e-01,
	2.445134137142996e+00,
	3.754408661907416e+00
};

/**
 * norminv(x)
 *
 * Lower tail quantile for standard normal distribution function.
 *
 * This function returns an approximation of the inverse cumulative
 * standard normal distribution function.  I.e., given P, it returns
 * an approximation to the X satisfying P = Pr{Z <= X} where Z is a
 * random variable from the standard normal distribution.
 *
 * The algorithm uses a minimax approximation by rational functions
 * and the result has a relative error whose absolute value is less
 * than 1.15e-9.
 *
 * Author:      Peter John Acklam
 * Time-stamp:  2002-06-09 18:45:44 +0200
 * E-mail:      jacklam@math.uio.no
 * WWW URL:     http://www.math.uio.no/~jacklam
 *
 * C implementation adapted from Peter's Perl version by Philippe De Brouwer 
 * and re-written as a function template (in stead over function overloading 
 * as this results in more compact code)
 * 
 * note: 
 *  - requires
 *      * include <math.h>
 *      * include <errno.h>
 */

#define LOW 0.02425
#define HIGH 0.97575
template <class type> type norminv(type p)
{
	type q, r;
	errno = 0;
	if (p < 0 || p > 1)
	{
		errno = EDOM;
		return 0.0;
	}
	else if (p == 0)
	{
		errno = ERANGE;
		return -HUGE_VAL /* minus "infinity" */;
	}
	else if (p == 1)
	{
		errno = ERANGE;
		return HUGE_VAL /* "infinity" */;
	}
	else if (p < LOW)
	{
		/* Rational approximation for lower region */
		q = sqrt(-2*log(p));
		return (((((c[0]*q+c[1])*q+c[2])*q+c[3])*q+c[4])*q+c[5]) /
			((((d[0]*q+d[1])*q+d[2])*q+d[3])*q+1);
	}
	else if (p > HIGH)
	{
		/* Rational approximation for upper region */
		q  = sqrt(-2*log(1-p));
		return -(((((c[0]*q+c[1])*q+c[2])*q+c[3])*q+c[4])*q+c[5]) /
			((((d[0]*q+d[1])*q+d[2])*q+d[3])*q+1);
	}
	else
	{
		/* Rational approximation for central region */
    		q = p - 0.5;
    		r = q*q;
		return (((((a[0]*r+a[1])*r+a[2])*r+a[3])*r+a[4])*r+a[5])*q /
			(((((b[0]*r+b[1])*r+b[2])*r+b[3])*r+b[4])*r+1);
	}
}

/**
 * Phi(x) 
 * 
 * calculates the inverse comulative normal distribution
 * note:  - requires <cmath>
 *        - in stead of function overloading we use a template (shorter code and only one version)
 */
template <class type> type phi(type x)
{
    // constants
    type a1 =  0.254829592;
    type a2 = -0.284496736;
    type a3 =  1.421413741;
    type a4 = -1.453152027;
    type a5 =  1.061405429;
    type p  =  0.3275911;

    // Save the sign of x
    int sign = 1;
    if (x < 0)
        sign = -1;
    x = fabs(x)/sqrt(2.0);

    // A&S formula 7.1.26
    type t = 1.0/(1.0 + p*x);
    type y = 1.0 - (((((a5*t + a4)*t) + a3)*t + a2)*t + a1)*t*exp(-x*x);

    return 0.5*(1.0 + sign*y);
}


/**
 * 
 * fast_erfinv
 * 
 * calculates the inverse error function
 * (correct up to 6 digits)
*/
inline float fast_erfinv(float x)
{
  float tmp;
  int   neg;

  if((neg=(x < 0.0)))  x = -x;
  if(x <= 0.7)
    {
      tmp = x*x;
      x *= (((-0.140543331*tmp+0.914624893)*tmp-1.645349621)*tmp+0.886226899)/((((0.012229801*tmp-0.329097515)*tmp+1.442710462)*tmp-2.118377725)*tmp+1.0);
    }
  else
  {
    tmp = sqrt(-log(0.5*(1.0-x)));
    x = (((1.641345311*tmp+3.429567803)*tmp-1.624906493)*tmp-1.970840454)/((1.637067800*tmp+3.543889200)*tmp+1.0);
  }
 return(neg?-x:x);
}


/**
 * 
 * erfinv
 * 
* calculates the inverse error function.
* Uses fast_erfinv and performs a two steps of Newton-Raphson correction to
* achieve full accuracy.
*/
double erfinv(double x)
{
  double res;

  res  = fast_erfinv(x);
  res -= (erf(res)-x)*exp(res*res)*0.886226925452757941;
  res -= (erf(res)-x)*exp(res*res)*0.886226925452757941;
  return(res);
}
