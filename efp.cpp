/*! \mainpage eFinancialPlanner Prototype V1.0
 * 
 * \copy Philippe J.S. De Brouwer
 *
 * \section intro_sec Introduction
 *
 * This software is a first effort to implement Maslowian Portfolio Theory in a fully automated way.
 * 
 * Maslowian Portfolio Theory has been proposed by Prof. Dr. Philippe J.S. De Brouwer in 2008 (Journal of Asset 
 * Management, Vol.9, 6, pp. 359--365). This theory is the first effort since Markovicz' Modern Portfolio Theory from
 * 1952 to propose a prescriptive portfolio theory that allows for multi-goal investing (a phenomenon also called 
 * ''mental accounting'') that was well descrived in the descriptive theory ''Behavioural Portfolio Theory'' of 
 * Hersh Shefrin and Meir Statman in 2001.
 *
 * The theory ignores the modern myth of ''the investor's risk profile''. The concept that
 * an investor should have one risk profile as used by Markovicz as a working hypthesis is based on magical thinking
 * and results rather from the need of having such concept than from a real theory underpinning it.
 * 
 * The idea is to start from the investor and his/her world with his/her priotities in life. It is from this life-goals
 * and their parameters that we derive the necessary paramters to find an optimal investment portfolio per investment goal.
 * 
 *
 * \section compil_sec Compilation
 *
 * g++ -Wall  -I/usr/include/cppconn  efp.cpp -o OUTFILE -lmysqlcppconn -lcgicc\n
 * or optimal compilation:\n
 * g++ -Wall  -I/usr/include/cppconn  efp.cpp -o /usr/lib/cgi-bin/$OUTFILE -lmysqlcppconn /usr/lib/libcgicc.a -std=c++11  -finline-small-functions
 *
 * \section install_sec Depends on
 *
 * This software is based on an open source stack. 
 * Compiled it runs on a linux (Debian) system and via Apache it provides HTML5 to the browser and uses CSS3 to present 
 * the data. It should be fairly straightforward to make it work on other platforms.
 *
 * 
 *  -  Linux operating system 
 *
 *  -  gnu C++ compiler collection\n
 *         apt-get install build-essential manpages-dev -y\n
 *         apt-get install cmake -y
 * 
 *  -  MySQL databae\n
*          apt-get install mysql-server -y \n
*          apt-get install mysql-client -y \n
 * 
 *  -  Apache2 web server\n
 *         sudo apt-get install apache2\n
 *         sudo a2enmod cgi\n
 *         sudo service apache2 restart
 *
 *  -  msql connector: mysqlcppconn \n
 *         sudo apt-get install libmysqlcppconn-dev
 * 
 *  -  cgicc \n
 *         sudo apt-get install libcgicc5-dev
 * 
 *  -  useful:\n
 *          apt-get install doxygen -y
 * 
 **/


///Marco's:
//#define LEND_RATE 0.1             ///< the rate at which people can lend money expressed as a percentage per year (eg. 0.1 = 10%)
#define SECONDS_IN_MONTH 2629800   ///< the number of seconds in the average month = 60 * 60 * 24 * 365.25 / 12
#define MAX_AGE  150               ///< the maximum age allowed in the goals
#define MIN_ALPHA 0.095            ///< = (1 - confidence_level) for the most important goal
#define MAX_ALPHA 0.35             ///< = (1 - confidence_level) for the least important goal
#define ALPHA_UPPER_LIMIT 0.45     ///< the upper limit for all alpha's to be used
#define ALPHA_LOWER_LIMIT 0.1      ///< the lower limit for all alpha's to be used
//#define ALPHA_PLOT_LOW  0.1        ///< the low alpha value to plot
//#define ALPHA_PLOT_HIGH 0.9        ///< the high alpha to plot
#define RAINY_DAY_MONTH_NBR 3      ///< the artificial horizon in months for the "rainy day goal"
#define RETIREMENT_AGE 65          ///< the standard retirement age (applied to everyone!)
#define SIMULATE_TILL_DEFAULT 90   ///< the standard age to stop the simulation
#define MIN_YEARS_TO_SIMULATE 2    ///< the minimal number of years that can be simulated with this tool
#define NBR_ITERATIONS 20          ///< number of iterations in goalseek procedures
#define PRECISSION 0.000001        ///< equals roundup (1 / 2^NBR_ITERATIONS)
#define CURR_LEN 14                ///< the maximum length of an amount in number of digits (eg. 14)
#define NBR_TABS 7                 ///< number of tabs in the main menu of the software
#define SHOW_WAITGIF_FROM 5        ///< after this step the wait-gif will be shown (befor this step not as these are easy steps without calcuations)
#define NBR_SUB_TABS 3             ///< maximum number of tabs used in the sub-menu
#define NBR_RIGHT_MENU 4           ///< the number of menu items floated to the right
#define INPUT_WIDTH_TEXT 15        ///< the widht of input-text field in all forms
#define INPUT_WIDTH_FLOAT 5        ///< the widht of an input field for a float
#define INPUT_WIDTH_INT 2          ///< the widht of an input field for an int
//define NBR_COLS_SP                ///< the number of columns for the savings plan
#define MAX_MONTHS_TO_SAFEST 3     ///< the maximum number of months for realization_monthNbr to be forced to the safest portfolio
#define NBR_SCALE 5                ///< the number of items in a ordinal scale   (labels are in t_scale125i2s)
#define DEFAULT_SCALE 3            ///< the default value to use for preferences (on a scale from 1 to 5)
#define MAX_SCALE 5                ///< the maximum value for the scale (5)      (on a scale from 1 to 5)
#define MIN_SCALE 1                ///< the minimum of the scale (1)             (on a scale from 1 to 5)
#define MAX_MNTHS_2_SIMULATE 600   ///< the maximum number of months that we allow to visualize a simulation
#define MIN_MNTHS_2_SIMULATE 1     ///< the maximum number of months that we allow to visualize a simulation
//#define SHOW_Vexp_not_Vmed         ///< if this variable is defined the plots will show the expected value and not the median

// TODO find automatically:
#define NBR_ASSET_CLASSES 10        ///< the nunmber of asset classes (not dynamically updated!)
// uses previous
//#define INDEX(x,y) ((x-1)+((NBR_ASSET_CLASSES)*(y-1))) ///< this macro allows to address int cell = array[INDEX(2,3)]; in stead of  array[2+NBR_ASSET_CLASSES*3]; (using a one dimensional array to store a two dimnesional one!)
#define INDEX(x,y) ((y-1)+((NBR_ASSET_CLASSES)*(x-1))) ///< this macro allows to address int cell = array[INDEX(2,3)]; in stead of  array[2+NBR_ASSET_CLASSES*3]; (using a one dimensional array to store a two dimnesional one!)
/*#define INDEX(x,y) ((x)+((NBR_ASSET_CLASSES)*(y))) ///< this macro allows to address int cell = array[INDEX(2,3)]; in stead of  array[2+NBR_ASSET_CLASSES*3]; (using a one dimensional array to store a two dimnesional one!)*/



//#define DEBUG


#include <iostream>
#include <string>
#include <ctime>
#include <vector>
#include <map>
#include <unordered_map>
#include <math.h>
#include <locale>
#include <iomanip>        // used in the curr_format() function
#include <errno.h>

#include "normdist.h"   // has to be loaded before cgicc,  conflicts with  typedef class cgicc::HTMLBooleanElement<cgicc::aTag> cgicc::a

#include <cgicc/Cgicc.h>
#include <cgicc/HTTPHTMLHeader.h>
#include <cgicc/HTMLClasses.h>
#include <cppconn/prepared_statement.h>

using namespace std;
using namespace cgicc;

Cgicc cgi;

/// global message variables
string error_message = "";
string std_message = "";
#ifdef DEBUG
std::string debug_info = "";
#endif

///mysql connection mysql connector from dev.mysql.com
#include <mysql_connection.h>
#include <driver.h>
#include <exception.h>
#include <resultset.h>
#include <statement.h>
#include <string.h>
#include <cmath>  ///< used in global_functions.h::phi(x)

///own include c++ files


#include "config.class.cpp"
config oConfig;


#include "t_personalize_Eng_UK.h" ///< the text for the questionnaire 
#include "texts_Eng_UK.h"         ///< most of the messages in one file, requires t_personalize_Eng_UK.h and config.class.cpp (and an oConfig object)
#include "t_disclaimer_Eng_UK.h"  ///< the text of the disclaimer
#include "global_functions.h"     ///< some small functions (mostly inline) to manipulate dates, etc. (requires texts_Eng_UK

///Global lists
unordered_map<string, int> goal_type_s2i =
{
  {"unallocated",       0},
  {"amount@date",       1},
  {"income from/to",    2},
  {"rainy day savings", 3},
  {"amount asap", 4}
};
unordered_map<int, string> goal_type_i2s =
{
  {0, "unallocated"},
  {1, "amount@date"},
  {2, "income from/to"},
  {3, "rainy day savings"}
};


///own c++ classes
//#include "breadcrumb.struct.cpp"


#include "db_helper.class.cpp"
db_helper db;


#include "bootstrap.namespace.cpp"
using namespace bootstrap;


#include "html_helper.class.cpp"
html_helper hh;

#include "frequency.class.cpp"
#include "currency.class.cpp"
cls_currency  oCurrency;

#include "asset_class.class.cpp"
asset_class oAssetClass;

#include "column.class.cpp"
#include "bona.class.cpp"
#include "bona_goal.class.cpp"
goal oGoal;
#include "bona_cf.class.cpp"
cash_flow  oCF;
#include "bona_asset.class.cpp"
asset oAsset;

#include "portfolio.class.cpp"
#include "market.class.cpp"
#include "investor.class.cpp"            // requires market.class
#include "aGOAL.struct.cpp"
#include "investment_problem.class.cpp"  // requires investor.class and portfolio.class
#include "simulation.class.cpp"          // requires investment_problem.class
#include "follow_up.class.cpp"           // requires simulation.class
#include "investor_ui.class.cpp"         // requires investor.class

investor_ui oInvestor;

/**
 *
 * main
 *
 */
int main (int argc, char **argv)
{
  
  try 
  { 
     oInvestor.set_investor_id_fromEnv();  // prune is_logged_in, get cookie, then check
                                           // if is_logged_in then the investor_id is set (otherwise it is 0)      }
  }
  catch (const std::exception& e) // reference to the base of a polymorphic object
    { 
      std::cout << "ERROR 010<br/>"; // most probably an appache issue or simialar
      std::cout << e.what(); // information from length_error printed
    }
  try 
  { 
     if (oInvestor.investor_id != 0) oInvestor.load_from_db(to_string(oInvestor.investor_id)); ///< the investor is loaded whenever it is available --> so full name will be available for example within the disclaimers
  }
  catch (const std::exception& e) // reference to the base of a polymorphic object
    { 
      std::cout << "ERROR 100<br/>"; // most probably unable to connect to the database
      std::cout << e.what(); // information from length_error printed
    }
  
  string action = cgi("a");
  
  /*
  // TEST
  action = "rERvol";
  oInvestor.investor_id = 1;
  // END TEST
  */
  
  if (action=="h" || action=="") oInvestor.home_screen();
  else if (action=="rf")  oInvestor.register_form();
  else if (action=="re")  oInvestor.register_exec();
  else if (action=="lf")  oInvestor.login_form();
  else if (action=="le")  oInvestor.login_exec();
  else if (action=="io")  oInvestor.logout();
  else if (action=="d")   oInvestor.show_disclaimer();
  else if (action=="gh")  oInvestor.goal_help_form();  ///< allows for non-logged in people to see the inventory
  else     // so for al other action codes check if the user is allowed to do it
  {
    if (oInvestor.investor_id == 0)
      {
        error_message = error_message + t_errMsg["loginFirst"];
        oInvestor.home_screen();
      }
      else
      {
	if (action=="al")       oInvestor.asset_list();
        else if (action=="aa")  oInvestor.asset_add();
        else if (action=="ae")  oInvestor.asset_edit();         ///< show edit form
        else if (action=="as")  oInvestor.asset_save();         ///< execute the edit (when save is pressed)
        else if (action=="ad")  oInvestor.asset_delete();
        else if (action=="p")   oInvestor.personalize_screen(); ///< personalisation
        else if (action=="ps")   oInvestor.personalize_save();   ///< personalisation ///< save personalisation
        else if ((action=="rERvol") || (action=="rER") || (action=="rvol") || (action=="rcorr")) oInvestor.personalize_reload(action);   ///< personalisation
        else if (action=="gh")  oInvestor.goal_help_form();     ///< show the help screen to add goals in a more supported way
        else if (action=="ghs") oInvestor.goal_help_save();     ///< save the relevant goals and show the list of goals
        else if (action=="gl")  oInvestor.goal_list();          ///< show the list of investment goals
        else if (action=="ga")  oInvestor.goal_add();           ///< add one goal
        else if (action=="ge")  oInvestor.goal_edit();          ///< edit one goal
        else if (action=="gs")  oInvestor.goal_save();          ///< save one goal
        else if (action=="gd")  oInvestor.goal_delete();        ///< delete one goal
        else if (action=="cl")  oInvestor.cash_flow_list();     ///< show the list of investment cash_flows
        else if (action=="ca")  oInvestor.cash_flow_add();      ///< add one cash_flow
        else if (action=="ce")  oInvestor.cash_flow_edit();     ///< edit one cash_flow
        else if (action=="cs")  oInvestor.cash_flow_save();     ///< save one cash_flow
        else if (action=="cd")  oInvestor.cash_flow_delete();   ///< delete one cash_flow
        else if (action=="f")   oInvestor.feedback();           ///< show feedback
        else if (action=="b")   oInvestor.implementation();     ///< show practical solutions
        else if (action=="s")   oInvestor.show_simulation();    ///< simulation
        else if (action=="fu")  oInvestor.show_follow_up();     ///< follow_up dashboard
        else if (action=="ie")  oInvestor.account_screen();     ///< edit the account information
        else if (action=="is")  oInvestor.account_save();       ///< save the account information
        else if (action=="se")  oInvestor.config_screen();      ///< edit the settings information
        else if (action=="ss")  oInvestor.config_save();        ///< save the settings information
        else  {oInvestor.home_screen();}
        oInvestor.update_last_activity_at();                    ///< do this after the customer has the screen displayed
      }
  }
  return 0;  // to avoid Apache errors
}
