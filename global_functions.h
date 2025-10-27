/// global variables
const float Pi = 3.141593;

/// global functions

/**
* tm_now
* returns the date in tm-format for a given number of months in the future
* the default is 0 months in the future, hence "now"
*/
inline tm get_tm(int monthNbr = 0)
{
 time_t t = time(0);   // get time now
 struct tm *tm_date;
 tm_date = localtime(&t);
 tm_date->tm_year += floor(monthNbr / 12);
 monthNbr = monthNbr % 12;
 while (monthNbr > 0)
 {
   if (tm_date->tm_mon == 11)
   {
     tm_date->tm_mon = 0;
     tm_date->tm_year++;
   }
   else
   {
     tm_date->tm_mon++;
   }
   monthNbr--;
 }
 mktime(tm_date);  //normalize the result
 
 return *tm_date;
}

/**
 *tm2Mnbr
 * converts a date into a number of months between now and the date
 */
inline int tm2Mnbr(tm tmDate) {
  double x;
  time_t now;
  time(&now);
  x = difftime(mktime(&tmDate),now);
  x = x / SECONDS_IN_MONTH + 0.5;      //x = x / 60 / 60 / 24 / 30.4375 + 0.5;
  return (int) x;
}

/************* tm2DateStr ************/
// returns a string YYYY-MM-DD
inline string tm2DateStr(tm tmDate)
{
  return (to_string(tmDate.tm_year + 1900) + "-" + to_string(tmDate.tm_mon + 1) + "-" + to_string(tmDate.tm_mday)); }

/**
 * dateStr2tm
 * 
 * converts a date string of the form YYYY-MM-DD into a tm
 */
inline void dateStr2tm(string dStr, tm * target_tm) 
{
  struct tm *xDate;
  xDate = target_tm;
  memset(xDate, 0, sizeof(struct tm));
  strptime(dStr.c_str(), "%Y-%m-%d", xDate);
}

/**
 * dateStr2Mnbr
 *
 * converts a date string of the form YYYY-MM-DD to a month number
 */
inline int dateStr2Mnbr(string dStr) 
{
  struct tm xDate;
  dateStr2tm(dStr, &xDate);
  return tm2Mnbr(xDate);
}

/**
 * mNbr2dateStr
 * 
 * converts a month number to a date-string
 */
inline string mNbr2dateStr(int monthNbr = 0)
{
  struct tm tm_date;
  tm_date = get_tm(monthNbr);
  return tm2DateStr(tm_date);
}

/**
 * is_valid_dateStr
 * checks is the string is a valid ISO date of the form YYY-MM-DD
 */
inline bool is_valid_dateStr(string theDate) {
	bool rc = true;
	struct tm tmDate;
//	if (theDate.length() != 10) rc = false;
	if (!strptime(theDate.c_str(), "%Y-%m-%d", &tmDate)) rc = false;
	return rc;
}

/**
 * returns the sum of element of a map which elements are numbered from 1 to N
 */
inline float flSum(std::map<int, float>* theMap, int N) {
  int k;
  float theSum = 0;
  for (k = 0; k <= N; k++) {theSum += (*theMap)[k];}
  return theSum;
}

/**
 * thousand_separator
 *
 * returns a string with thousand separator added for the integer part of the amount
 */
void thousand_separator(float x, char* s) {
    int j , i = 0, k = 0, ix = (x >= 0 )?(int)floor(x):(int)ceil(x);
    //char s[50];
    if( ix < 0)//test if the number is negative
        {
            strcpy(s,"-");
            ix *= -1;
        }
        else s[0] = '0'; //strcpy(s,"");
        int temp = ix;
        int p = 1;
        while( temp > 0) //counting number of digits
        {
            temp /= 10;
            p *= 10;
            i++;
        }
        j = i % 3;
        p /= 10;

        while( i > 0 )//display integer number with 1000 seperator
        {
            s[k] = char ((ix/p) +'0');
            ix %= p;
            p /= 10;
            i--;
            k++;
            j--;
            if ((k % 3 == 0 && i > 0)||(j == 0 && i > 2) )
            {
                strcat(s,",");
                k = 0;
            }
        }
}

/**
 * currFormat()
 *
 * this function converts a given number into currency format followed by EUR
 */
/*inline string currFormat(float x, string theCurr) {
  char s[50], s2[30];
  thousand_separator(x,s2);
  strcpy(s, s2);
  sprintf(s2,"%.02f", x - floor(x));
  strcat(s,s2);
//  sprintf(s,"%.02f", x);
  if (theCurr == "EUR") strcat(s," &#8364;");
    else strcat(s,theCurr.c_str());
  return s;
}*/
inline string currFormat(float x, string theCurr) {
  char s[50];
  sprintf(s,"%.02f", x);
  if (theCurr == "EUR") strcat(s," &#8364;");
    else strcat(s,theCurr.c_str());
  return s;
}


/**
 * curr_format
 *
 * inspired on http://www.arachnoid.com/cpptutor/student3.html
 *
 * needs: <iostream>, <iomanip>, <string>
 */

//using namespace std;

string curr_format(float dv, string the_curr = "")
{
//  const int width = CURR_LEN;
  const string radix = ".";
  const string thousands = ",";
  string the_sign, unit;
  if        (the_curr == "EUR") unit = " &#8364;";
    else if (the_curr == "USD") unit = " &#36;";
    else if (the_curr == "GBP") unit = " &#163;";
    else if (the_curr == "JPY") unit = " &#165;";
    else                        unit = the_curr;
  if (dv < 0)
    {
      dv = - dv;
      the_sign = " -";
    }
    else
    {
      the_sign = "";
    }
  unsigned long v = (unsigned long) ((dv * 100.0) + .5);
  string fmt,digit;
  int i = -2;
  do {
    if(i == 0) {
      fmt = radix + fmt;
    }
    if((i > 0) && (!(i % 3))) {
      fmt = thousands + fmt;
    }
    digit = (v % 10) + '0';
    fmt = digit + fmt;
    v /= 10;
  i++;
  }
  while((v) || (i < 1));
  //cout << unit << setw(width) << fmt.c_str() << endl;
  return unit + the_sign + fmt;
}


/**
 * date_format_tm
 * 
 * output the date in a standard format
 */
inline string date_format_tm(tm * the_tm)
{
  return to_string(the_tm->tm_year + 1900) + "-" + to_string(the_tm->tm_mon + 1) + "-" + to_string(the_tm->tm_mday);
}

/**
 * date_format_dateStr
 * 
 * output the date in a standard format
 */
inline string date_format_dateStr(string s)
{
  struct tm the_tm;
  dateStr2tm(s, &the_tm);
  return to_string(the_tm.tm_year + 1900) + "-" + to_string(the_tm.tm_mon + 1) + "-" + to_string(the_tm.tm_mday);
}

/**
 * round2str
 * 
 * rounds a float to a certain number of digits after the decimal and returns it as a string
 */
inline string round2str(float x, int nbr_digits = 0)
{
  string s = "";
  if (x < 0) s = "-" + s;
  x = abs(x);
  if (nbr_digits> 0)
  {
    s = s + to_string((int) x);
    int x_dec = round((x - (int)x) * pow(10, nbr_digits));
    s = s + "." + to_string(x_dec);
  }
  else
  {
    s = s + to_string((int)(x + 0.5));
  }
  return s;
}

/**
 * parse months2yms
 * 
 * parses a number of months into a year-month string
 * which is something like "1 year and 3 months"
 */
inline string months2yms(int m)
{
  string s;
  int yrs = (int)(m /12);
  if (yrs >= 2)       s = to_string(yrs) + " " + t_years;
  else if (yrs >= 1)  s = to_string(yrs) + " " + t_year;
  else                s = "";
  
  m = m - yrs * 12;
  
  if ((yrs != 0) && (m > 1)) s = s + " " + t_and + " ";
  
  if (m >= 2)       s = s + to_string(m) + " " + t_months;
  else if (m >= 1)  s = s + to_string(m) + " " + t_month;
  
  if ((yrs == 0) && (m == 0)) s = "0 " + t_months;
  
  return s;
}

/**
 * add0
 * 
 * adds a zero befor a number if it is smaller than the desired minimum length eg
 * 
 * x = the number to be formatted
 * n = the minimal number of digits to make
 * 
 */
inline string add0(int x, int n = 1)
{
  string s = "";
  int    digits;
  for (digits = 1; digits <= n; digits++)
  {
    if (x < pow(10,digits)) s = s + "0";
  }
  s = s + to_string(x);
  return s;
}

/**
 * captialize
 * 
 * capitalizes the first letter of a string
 */
inline string capitalize (string s)
{
    bool cap = true;

    for(unsigned int i = 0; i <= s.length(); i++)
    {
        if (isalpha(s[i]) && cap == true)
        {
            s[i] = toupper(s[i]);
            cap = false;
        }
        else if (isspace(s[i]))
        {  
            cap = true;
        }
    }
    return s;
}