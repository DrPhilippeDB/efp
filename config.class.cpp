/**
 *
 * class config
 *
 * copyright: (c) Philippe De Brouwer 2015
 *
 * last modification:
 *
 */

#define LOCAL  ///< comment out if on a production server!!!


class config
{
public:
  
  /// Presentation
  char   layout             = '2';    ///< 1=Traditional (base2.css) | 2=Responsive (bootstrap)
  char   language           = '1';    ///< 1=UK English
  bool   show_aside         = false;  ///< whether or not to show the side-box
  char   font_combination   = '5';    ///< 1=Corben&Nobile, 2=Droid (Serif and Sans), d = default (non-google fonts), 3=Ubuntu+Sans, 4=Ubuntu+Vollkorn, 5=handwritten+sans, 6 = handrwitten titles+serif! (pref 3 and 5)
  const bool parse_wrapper  = false;  ///< true will turn of the rendering of the menu related to the soft_server_url
  const string wrapper_name = "Maslowian";
  const string wrapper_url  = "http://goal-invest.com";
  const string soft_name    = "Goal Ranking 1";
  const string soft_version = "V0.6.0";
  std::vector<int> total_portf_monthNbrs = {1,12,24};  ///< the month numbers used to show the total portfolio composition
  bool show_social          = false;
  bool merge_ER_vol         = true;    ///< true to show ER and vol together in one table in the "Personalize" screen
  bool simul_show_table     = false;  ///< true if we show the table of E[R] and vol in the simulation-overview
  int impl_nbr_months       = 12;      ///< the number of months that the savings plan has to be shown in the implementation-screen
  
  /// Math
  string risk_function      = "VaR";
  float  horizon_min        = 1 / 12;    ///< horizon that will result in the lowest alpha  (in YEARS)
  float  horizon_max        = 25;        ///< horizon that will result in the highest alpha (in YEARS)
  float  alpha_max          = 0.35;      ///< maximum value for alpha
  float  alpha_min          = 0.025;     ///< minimum value for alpha
  float  horizon_portfolio_min  = 0.5;   ///< the horizon BELOW which only the most safe portfolio is acceptable
  float  horizon_portfolio_max  = 7.0;   ///< the horizon ABOVE which even the most risky portfolio is acceptable
  
  /// Database
  const string db_host      = "tcp://127.0.0.1:3306";
  const string db_name      = "efp";
  const string db_user      = "efp";
  const string db_pwd       = "efp.cger";
  const string tbl_prefix   = "pfp4";       ///< tables start with "" + oConfig.tbl_prefix + "_" if the prefix is eg. "tbl" then we have "tbl_invesotrs"
  
  
  /// Apache relevant parameters
  const string soft_file       = "pfp6.cgi";

#ifdef LOCAL
  const string soft_server_url = "http://localhost";
  const string www_dir         = "/efp/";
  const string img_dir         = "/efp/img/";
  const string css_dir         = "/efp/style/";
  const string soft_dir        = "/cgi-bin/";  ///< this is the directory used by the webserver to locate the software (not the physical location)
  const string scripts_dir     = "/efp/scripts/";
#else  
  const string soft_server_url = "http://www.maslowian.com";
  const string soft_dir        = "/cgi-bin/";  ///< this is the directory used by the webserver to locate the software (not the physical location)
  const string www_dir         = "/";
  const string img_dir         = "/efp/img/";      ///< the directory for the pictures for the aside box
  const string css_dir        = "/efp/style/";
  const string scripts_dir    = "/efp/scripts/";
#endif  
  string soft_url = this->soft_server_url + this->soft_dir + this->soft_file;
  const std::map<int, string> photos_phdb = {{1,"phdb/ZM5K1325_01.jpg"}, {2,"phdb/ZM5K1312_01b.jpg"},
    {3,"phdb/ZM5K1302_01c.jpg"},{4,"phdb/ZM5K1313_01c.jpg"}, {5, "phdb/gsc2015-1.jpg"}, {6, "phdb/gsc2015-3.jpg"}};

  
  bool load_from_db(int uid);
  bool load_from_env();
  bool save_to_db  (int uid);
  
  bool set_layout          (string set_val);
  bool set_language        (string set_val);
  bool set_show_aside      (string set_val);
  bool set_font_combination(string set_val);
  bool set_simul_show_table(string set_val);
  bool set_show_social     (string set_val);
  bool set_risk_function   (string set_val);
  bool set_impl_nbr_months (string set_val);
  bool set_merge_ER_vol    (string set_val);
};

/**
 * load_from_env
 */
bool config::load_from_env()
{
  bool rc = true;
  rc = rc && set_layout          (cgi("ly"));
  rc = rc && set_language        (cgi("la"));
  rc = rc && set_show_aside      (cgi("sa"));
  rc = rc && set_font_combination(cgi("fc"));
  rc = rc && set_simul_show_table(cgi("sst"));
  rc = rc && set_show_social     (cgi("ss"));
  rc = rc && set_risk_function   (cgi("rf"));
  rc = rc && set_impl_nbr_months (cgi("inm"));
  rc = rc && set_merge_ER_vol    (cgi("mev"));
  if (rc)
  {
    return true;
  }
  else
  {
    error_message = error_message + "<li>Failed to load config from env Err#567</li>";
    return false;
  }
}


/**
 *  load_from_db
 */
bool config::load_from_db(int uid)
{
  // not needed as this is done when a user is loaded
  return true;
}

/**
 *  load_from_db
 */
bool config::save_to_db(int uid)
{
  string s;
  bool success = true;
  s = "UPDATE " + this->tbl_prefix + "_investors SET " + "c_layout = \"";
  s.push_back(this->layout);
  s = s + "\", c_language = \"";
  s.push_back(this->language);
  s = s + "\", c_font_combination = \"";
  s.push_back(this->font_combination);
  s = s + "\", c_show_aside = \""     + to_string(this->show_aside) + "\" ";
  s = s + ", c_show_social = \""      + to_string(this->show_social) + "\" ";
  s = s + ", c_merge_ER_vol = \""     + to_string(this->merge_ER_vol) + "\" ";
  s = s + ", c_simul_show_table = \"" + to_string(this->simul_show_table) + "\" ";
  s = s + ", c_impl_nbr_months = "    + to_string(this->impl_nbr_months);
  s = s + ", c_risk_function = \""    + this->risk_function + "\" ";
  s = s + " WHERE investor_id = "     + to_string(uid) + ";";      
  //error_message = error_message + "<li>" + s + "</li>";
try
  {

    sql::Driver *driver;
    sql::Connection *con;
    sql::Statement *stmt;
    //sql::ResultSet *res;
    //sql::PreparedStatement *pstmt;
    // Create a connection
    driver = get_driver_instance();
    con = driver->connect(this->db_host,this->db_user,this->db_pwd);
    con->setSchema(this->db_name);


    stmt = con->createStatement();
    //res = stmt->executeQuery(s);   // ===> if it is supposed to return a resultset
    stmt->execute(s);                // ===> if it is NOT supposed to return a resultset
  } //try

  catch (sql::SQLException &e)
    {
      success = false;
#ifdef DEBUG
    cout << "# ERR: SQLException in " << __FILE__;
    cout << "(" << __FUNCTION__ << ") on line " << __LINE__ << endl;
    cout << "# ERR: " << e.what();
    cout << " (MySQL error code: " << e.getErrorCode();
    cout << ", SQLState: " << e.getSQLState() << " )" << endl;
#endif
    }
//  if (EXIT_SUCCESS == 0) {return true;}  else  {return false;}   // return EXIT_SUCCESS;
  if (!success)
  {
    error_message = error_message + "<li>error saving the configuration Errno #908</li>";
  }

  return success;
}

/**
 *  set_layout
 */
inline bool config::set_layout(string set_val)
{
  //error_message = error_message + "<li>ly:" + cgi ("ly") + "</li>";
  const char *ch_layout_nbr = set_val.c_str();
  switch (*ch_layout_nbr)
  {
    case '1':
    case '2':
      this->layout = *ch_layout_nbr;
      return true;
      break;
    default:
      error_message = error_message + "<li>Failed to set layout Error#133 (tried value:" + set_val + ")</li>";
      return false;
      break;
  }
}

/**
 * set_font_combination
 */
inline bool config::set_font_combination(string set_val)
{
  const char *chp = set_val.c_str();
  switch (*chp)
  {
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
      this->font_combination = *chp;
      return true;
      break;
    default:
      error_message = error_message + "<li>Failed to set font combination Error#135</li>";
      return false;
      break;
  }
}

/**
 * set_language
 */
inline bool config::set_language(string set_val)
{
  const char *chp = set_val.c_str();
  switch (*chp)
  {
    case '1':
      this->language = *chp;
      return true;
      break;
    default:
      error_message = error_message + "<li>Failed to set language Error#134: " + set_val + " </li>";
      return false;
      break;
  }
this->language = '1';
return true;
}

/**
 * set_risk_function
 */
inline bool config::set_risk_function(string set_val)
{
  //note only VaR allowed for now.
  risk_function = "VaR";
  return true;
}

/**
 * set_show_aside
 */
inline bool config::set_show_aside(string set_val)
{
  // uses true as default
  if (set_val == "1") 
  {
    this->show_aside = true;
    return true;
  }
  else
  {
    this->show_aside = false;
    return true;
  }
}

/**
 * set_show_social
 */
inline bool config::set_show_social(string set_val)
{
  // uses true as default
  if (set_val == "1") 
  {
    this->show_social = true;
    return true;
  }
  else
  {
    this->show_social = false;
    return true;
  }
}

/**
 * set_simul_show_table
 */
inline bool config::set_simul_show_table(string set_val)
{
  // uses true as default
  if (set_val == "1") 
  {
    this->simul_show_table = true;
    return true;
  }
  else
  {
    this->simul_show_table = false;
    return true;
  }
}

/**
 * set_merge_ER_vol
 */
inline bool config::set_merge_ER_vol(string set_val)
{
  // uses true as default
  if (set_val == "1") 
  {
    this->merge_ER_vol = true;
    return true;
  }
  else
  {
    this->merge_ER_vol = false;
    return true;
  }
}


/**
 * set_impl_nbr_months
 * 
 * sets the variable: impl_nbr_months
 * 
 */
inline bool config::set_impl_nbr_months(string set_val)
{
  int i_val = atoi(set_val.c_str());
  // uses true as default
  if ((i_val >= 0) || (i_val <= 60)) 
  {
    this->impl_nbr_months = i_val;
    return true;
  }
  else
  {
    return false;
  }
}
