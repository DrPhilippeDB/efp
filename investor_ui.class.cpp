/**
 *
 * class investor
 *
 * copyright: (c) Philippe De Brouwer 2014
 *
 * last modification: 2014-08-25
 * 
 * This class holds the basic functionality to use an investor: retrieve it from database, save, edit and load the_goal
 * essential parameters related to the investor him/herself.
 *
 */

class investor_ui : public investor
{
public:
  investor_ui();
//  int    investor_id;
//  string user_name;
//  string first_name;
//  string last_name;
//
//  string currency;
//  struct tm birth_date;

//  char active_actions[6] = "11000";  //e.g. 11000 for someone who has logged in but did nothing else
  int  active_action = 1;            // eg. 1 for the home screen

  bool set_investor_id      (const string& s);
  bool set_user_name        (const string& s);
  bool set_first_name       (const string& s);
  bool set_last_name        (const string& s);
  bool set_password         (const string& s);
  bool set_currency         (const string& s);
  bool set_birth_date       (const string& s);
  bool set_simulate_till_age(const string& s);
  bool is_logged_in  ();
  void logout        ();
  bool set_investor_id_fromEnv();
  void login         ();
  void update_last_activity_at();

//inherited:  string get_full_name();
//inherited:  float age(int Mnbr = 0);
//inherited:  int months2simulate();

  string parse_user_info(bool parse_wrapper = true);
  
  void home_screen();
  void show_home_screen_form();
  void register_form();
  void register_exec();
  void account_screen();
  void account_save();
  void config_screen();
  void config_save();
  void login_form();
  void login_exec();
  void show_disclaimer();
  void personalize_screen();
  void personalize_save();
  void personalize_reload(string action);

  void asset_list();
  void asset_add();
  void asset_edit();
  void asset_save();
  void asset_delete();

  void goal_help_form();
  void goal_help_save();

  void goal_list();
  void goal_add();
  void goal_edit();
  void goal_save();
  void goal_delete();

  void cash_flow_list();
  void cash_flow_add();
  void cash_flow_edit();
  void cash_flow_save();
  void cash_flow_delete();

  void feedback();
  void implementation();
  void show_simulation();
  void show_follow_up();
  void show_total_portfolio(investment_problem * oInvProbl);
  void plot_total_portfolio_ac(investment_problem * oInvProbl,int horizon_mnths);
  void parse_savings_plan(investment_problem * oInvProbl, int g); // show the savings plan for goal g

  html_helper hh;
  

private:
  #include "t_investor_ui.h"
#include "texts_Eng_UK.h"
#include "global_functions.h"
  void show_register_form_body();
  void show_account_form_body();
  void show_config_form_body();
  void show_goal_help_form_body();
  void show_login_form_body();
  void asset_list_body();
  void pie_plot(std::map<int, float> data, std::map <int, string> asset_list, string ref_code, string title , string colors);
  void plot_asset_composition(std::map<int, float> benchmark, int ref_number);
  // personalize:
  void personalize_form();
  void personalize_pref_table();
  void personalize_ER_table();
  void personalize_vol_table();
  void personalize_ERvol_table();
  void personalize_covar_table();
  void parse_simulation_duration_form(int nbrMonths, string action = "s");
  void parse_simulation_insight(simulation *oSim);
  void parse_form_open_personalize(string the_content);
  void parse_form_close_personalize(string the_content, bool show_reload = true);
  string button_to(string go_to, string description, char type_redir);
  void personalize_set_general();
  void personalize_set_prefs();
  void personalize_set_ER();
  void personalize_set_vol();
  void personalize_set_corr();
  void parse_goal_box(investment_problem * oInvProbl, int g, string s_var = "", string s_desc = "");
  void parse_title_leftmenu(string the_title);
  void parse_simulation_waring();
  void show_implementation(investment_problem * oInvestmentProbl);



  
  std::map<int, string> asset_class_names;  ///< this variable is to be filled out when needed

};


/**
 * CONSTRUCTOR
 */
investor_ui::investor_ui()
{
}

/**
 * parse_user_info
 */
string investor_ui::parse_user_info(bool parse_wrapper)
{
  string s;
  switch (oConfig.layout)
  {
    case '2' :
    s = "<div class=\"alert alert-info\">";
    s = s + "<h4>" + this->get_full_name() + "</h4>"
        + "<ul>"
        + "<li>" + t_b_currency + ": " + this->currency + "</li>"
        + "<li>" + t_b_date     + ": " + tm2DateStr(this->birth_date) + ", " + t_age + ": " + round2str(this->age(),1) + " " + t_yearsold + "</li>"
        + "<li>" + t_sim_till   + ": " + to_string((int)round(this->simulate_till_age)) + " " + t_yearsold + "</li>"
        + "</ul>"
	+ "</div>";
    break;
    case '1' :
    default  :
    s = "<div class=\"alert alert-info\">";
    s = s + "<h4>" + this->get_full_name() + "</h4>"
        + "<ul>"
        + "<li>" + t_b_currency + ": " + this->currency + "</li>"
        + "<li>" + t_b_date     + ": " + tm2DateStr(this->birth_date) + ", " + t_age + ": " + round2str(this->age(),1) + " " + t_yearsold + "</li>"
        + "<li>" + t_sim_till   + ": " + to_string((int)round(this->simulate_till_age)) + " " + t_yearsold + "</li>"
        + "</ul>"
	+ "</div>";
     break;
  }
  return s;
}


/**
 * button_to
 * 
 * type_redir = {a = action, u = url, s = secondary action (variable a2 is set)}
 * go_to is the action or the url
 */
inline string investor_ui::button_to(string go_to, string description, char type_redir)
{
  string s;
  s = "<button class=\"btn btn-primary\" onclick=\"location.href='";
  switch (type_redir)
  {
    case 'a': s = s + oConfig.soft_url   + "?a="; break;
    case 's': s = s + oConfig.soft_url   + "?a2="; break;
    case 'u': {};
    default : {};
  }
  s = s + go_to + "';\">";
  s = s + description; 
  s = s + "</button>";
  return s;
}


/** 
 * show_home_screen_form
 */
void investor_ui::show_home_screen_form()
{
  cout << "<div class=\"row-fluid\">";
  cout << "<div class=\"col-md-3 alert alert-info\">\n";
	
  cout << "<div id=\"X\">";
  show_login_form_body();
  cout << "<button class=\"btn btn-secondary btn-block\" id=\"btnX2Y\">" << t_rather_register << "</button>";
  cout << "</div>";

  cout << "<div id=\"Y\">";
  show_register_form_body();
  cout << "<button class=\"btn btn-secondary btn-block\" id=\"btnY2X\">" << t_rather_login << "</button>";
  cout << "</div>";

  cout << "</div>";
  cout << "</div>";

  
  return;
  
  switch (oConfig.layout)
  {
    case '2':
      cout <<    "<div class=\"row-fluid\">";
      cout <<       "<div class=\"col-md-3 alert alert-info\">\n";
		      show_register_form_body();
      cout <<       "</div>\n";
      cout <<       "<div class=\"col-md-1\"><center>&nbsp;or&nbsp;</center></div>\n";
      cout <<       "<div class=\"col-md-2 alert alert-info\" >";
		      show_login_form_body();
      cout <<        "</div>\n";
      cout <<     "</div>\n"; // row
      break;
    case '1':
    default:
      //cout << "<div class=\"container-fluid\">";
      cout <<    "<div class=\"row-fluid\">";
      cout <<       "<div class=\"span1\"></div>\n";
      cout <<       "<div class=\"span5 alert alert-info\">\n";
		      show_register_form_body();
      cout <<       "</div>\n"; // span
      cout <<       "<div class=\"span1\"><p class=\"center\">...OR...</p></div>\n";
      cout <<       "<div class=\"span4 alert alert-info\" >";
		      show_login_form_body();
      cout <<        "</div>\n"; // span
      cout <<     "</div>\n"; // row
      //cout << "</div>\n"; // container
  }
   
/*   cout << p("This simple process consists of three easy steps:");
   cout << "<img src=\"" << oConfig.www_dir << "/img/ranking.jpeg\" align=\"right\"/>";
   cout << ul();
   cout << li("<a href=\"" + oConfig.soft_url + "?a=rf\">Register</a> or <a href=\"" + oConfig.soft_url + "?a=lf\">Login</a>");
   if (investor_id == 0)
   {
      cout << li("STEP 1: Make an inventory of your assets and main cash-flows (income and expenses)");
      cout << li("STEP 2: Set Your personal financial goals");
      cout << li("STEP 3: Contemplate on the Feedback");
      cout << p(" ");
      cout << "<p>Next step: <button type=\"btn btn-primary\" class=\"btn btn-primary\" onclick=\"window.location.href=\'" + oConfig.soft_url + "?a=rf\'\">Register</button> or ";
      cout << "<button type=\"btn btn-primary\" class=\"btn btn-primary\" onclick=\"window.location.href=\'" + oConfig.soft_url + "?a=lf\'\">Login</button></p>";
      cout << p(" ");
   }
   else
   {
      cout << li("STEP 1: <a href=\"" + oConfig.soft_url + "?a=if\">Make an inventory of your assets and main cash-flows (income and expenses)</a>");
      cout << li("STEP 2: <a href=\"" + oConfig.soft_url + "?a=gf\">Set Your personal financial goals</a>");
      cout << li("STEP 3: <a href=\"" + oConfig.soft_url + "?a=f\">Contemplate on the Feedback</a>");
      cout << p(" ");
      cout << "<p>Next step: <button type=\"btn btn-primary\" onclick=\"window.location.href=\'" + oConfig.soft_url + "?a=gl\'\">Define Your Goals</button></p>";
      cout << p(" ");
   }
   cout << ul();*/
}



/**
 * home_screen
 *
 * displays the landing screen for the software
 */
void investor_ui::home_screen()
{
  hh.header(investor_id);
  hh.show_toolBar("home",is_logged_in()?get_full_name():"");
  hh.aside(t_aside["welcome"]);
  //hh.show_home();
  show_home_screen_form();
  hh.footer("home","welcome");
}

/**
 * register_form_body
 *
 * shows the register form on the screeen
 */
void investor_ui::show_register_form_body()
{
  cout << "<h2>" << t_Register << "</h2>";
  cout << "\n<form class=\"regform\" method=\"post\" action=\"" + oConfig.soft_url + "\">\n";
  cout << "<fieldset>\n";
  cout << "<ol>\n";
  cout << "<li>\n";
  cout << "<label for=\"email\">" << t_email << "</label><input type=\"email\" name=\"email\" autofocus=\"true\" required placeholder=\"boss@universe.org\">\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"password\">" << t_pwd << "</label><input type=\"password\" name=\"password\" required value=\"\" autocomplete=\"off\" placeholder=\"" << t_pwdmsg << "\" pattern=\"" << t_pwd_regex << "\" title=\"" << t_pwdmsg << "\">\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"password1\">" << t_repeat << " " << t_pwd << "</label><input type=\"password\" name=\"password1\" required value=\"\" autocomplete=\"off\" placeholder=\"8-10 characters\" pattern=\"(?=.*\\d)(?=.*[a-z])(?=.*[A-Z]).{8,}\" title=\"" << t_pwdmsg << " \">\n";
  
  //was: pattern=\"^(?=.{8,})(?=.[a-z])(?=.[A-Z])(?=.[\\d])(?=.[\\W]).$\"
  
  cout << "</li>\n<li>";
  cout << "<label for=\"first_name\">" << t_first_name << "</label><input type=\"text\" name=\"first_name\"   placeholder=\"FirstName\">\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"last_name\">" << t_last_name << "</label><input type=\"text\" name=\"last_name\"   placeholder=\"LastName\">\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"currency\">" << t_b_currency << "</label>" << oCurrency.dropDown_currency("EUR",true);  //show only the base currencies.
  //<input type=\"text\" name=\"currency\" value=\"EUR\" required placeholder=\"EUR\">\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"bdate\">" << t_b_date << "</label><input type=\"text\" id=\"datepicker\" data-date-format=\"yyyy-mm-dd\" data-date-viewmode=\"years\" required placeholder=\"yyyy-mm-dd\" title=\"" << t_b_date << "\" name=\"bdate\">\n";
//  cout << "<script>$('#datepicker').datepicker('setEndDate', '2012-01-01')</script>";

  cout << "<script type=\"text/javascript\">$('#datepicker').datepicker({format: \"yyyy-mm-dd\",         autoclose: true, todayBtn: false, setEndDate: \"2016-01-01\"});</script>";
  
  //cout << "<script type=\"text/javascript\">var nowTemp = new Date(); var now = new Date(nowTemp.getFullYear(), nowTemp.getMonth(), nowTemp.getDate(), 0, 0, 0, 0);   $('#datepicker').datepicker({onRender: function(date) { return date.valueOf() <= now.valueOf() ? 'disabled' : '';}}).on('changeDate', function(ev) { checkout.hide();}).data('datepicker');</script>";
  
  
  cout << "</li>\n<li>";
  cout << "<label for=\"simtill\">" << t_sim_till << "</label><input type=\"number\" required placeholder=\"90\" title=\"" << t_sim_till << "\" name=\"simtill\">\n";
  cout << "</li>\n<li>";
//  cout << "<label for=\"user_type\">e-mail</label><input type=\"radio\" name=\"user_type\" value=\"investor\" checked=\"checked\" />&nbsp;investor <input type=\"radio\" name=\"user_type\" value=\"advisor\" />&nbsp;advisor \n";
  cout << "</li>\n<li>";
  cout << "<input type=\"checkbox\" name=\"agree\" value=\"ragree\" required/>" << t_terms_pre << hh.terms_of_use() << t_terms_the << hh.privacy_policy() << t_terms_andthe << hh.cookie_policy() << ".";
  cout << "</li>\n<li>";
  cout << "<button class=\"btn btn-primary btn-block\" type=\"submit\" value=\"Submit\">" << t_Register << "</button>\n&nbsp;";
//  cout << "<button class=\"btn btn-primary\" type=\"reset\" value=\"reset\">Reset</button>\n&nbsp;";
  cout << "</li></ol>\n";
  cout << "</fieldset>";
  cout << "<input type=\"hidden\" name=\"a\" value=\"re\" />&nbsp;\n";
  cout << "</form>\n";
//  cout << t_regFrm["requiredFields"];
  cout << t_regFrm["policiesNote"];
}

/* **********************************************
 * register_form
 *
 * **********************************************/
void investor_ui::register_form()
{
  hh.header(investor_id);
  hh.show_toolBar("register");
  hh.aside(t_aside["register"]);
  show_register_form_body();
  hh.footer("register","register");
}


/**
 * show_account_form_body shows the account form to be edited
 */
void investor_ui::show_account_form_body()
{//cout << "<script>$('#sandbox-container input').datepicker({format: \"yyyy-mm-dd\"});</script>";
  cout << "<br>\n";
  cout << "<div class=\"well\">";
  cout << "\n<form class=\"" << ((oConfig.layout == '2')?"regform":"") << "\" method=\"post\" action=\"" << oConfig.soft_url << "\">\n";
  cout << "<fieldset>\n";
  cout << "<ol>\n";
  cout << "<li>\n";
  cout << "<label for=\"email\">" << t_email << "</label><input type=\"email\" name=\"email\" autofocus=\"true\" required placeholder=\"boss@universe.org\" value=\"" << user_name << "\">*\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"password_old\">" << t_oldpwd << "</label><input type=\"password\" name=\"password_old\" value=\"\" autocomplete=\"off\" placeholder=\"8-10 characters\" pattern=\"^(?=.{8,})(?=.*[a-z])(?=.*[A-Z])(?=.*[\\d])(?=.*[\\W]).*$\" title=\"" << t_pwdmsg << "\">**\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"password\">" << t_newpwd << "</label><input type=\"password\" name=\"password\" value=\"\" autocomplete=\"off\" placeholder=\"8-10 characters\" pattern=\"^(?=.{8,})(?=.*[a-z])(?=.*[A-Z])(?=.*[\\d])(?=.*[\\W]).*$\" title=\"" << t_pwdmsg << "\">**\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"password1\">" << t_newpwd << "</label><input type=\"password\" name=\"password1\" value=\"\" autocomplete=\"off\" placeholder=\"8-10 characters\" pattern=\"^(?=.{8,})(?=.*[a-z])(?=.*[A-Z])(?=.*[\\d])(?=.*[\\W]).*$\" title=\"" << t_pwdmsg << "\">**\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"first_name\">" << t_first_name << "</label><input type=\"text\" name=\"first_name\"  required placeholder=\"FirstName\"  value=\"" << first_name << "\">*\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"last_name\">" << t_last_name << "</label><input type=\"text\" name=\"last_name\"  required placeholder=\"LastName\"  value=\"" << last_name << "\">*\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"currency\">" << t_currency << "</label>" << oCurrency.dropDown_currency(currency,true) << "*\n" ;
  cout << "</li>\n<li>";
  cout << "<label for=\"bdate\">" << t_b_date << "</label><input class=\"datepicker\" data-date-format=\"yyyy-mm-dd\" data-date-viewmode=\"years\" required placeholder=\"yyyy-mm-dd\" title=\"" << t_b_date << "\" name=\"bdate\"  value=\"" << tm2DateStr(birth_date) << "\">*\n";
  cout << "<script>$('.datepicker').datepicker()</script>";
  cout << "</li>\n<li>";
  
//  cout << "<label for=\"user_type\">e-mail</label><input type=\"radio\" name=\"user_type\" value=\"investor\" checked=\"checked\" />&nbsp;investor <input type=\"radio\" name=\"user_type\" value=\"advisor\" />&nbsp;advisor *\n";
  cout << "</li>\n<li>";
//  cout << "<input type=\"checkbox\" name=\"agree\" value=\"ragree\" required/>I hereby confirm that I agree with Privacy and Cookie Policy.";
//  cout << "</li>\n<li>";
  cout << "<label for=\"simtill\">" << t_sim_till << "</label><input type=\"number\" required placeholder=\"110\" title=\"" << t_sim_till << "\" name=\"simtill\" value=\"" << simulate_till_age << "\" >*\n";
  cout << "</li>\n<li>";

  cout << "<button class=\"btn btn-primary\" type=\"submit\" value=\"Submit\">" << t_save << "</button>\n&nbsp;";
  cout << "<button class=\"btn btn-primary\" type=\"reset\" value=\"reset\">" << t_reset << "</button>\n&nbsp;";
  cout << "</li></ol>\n";
  cout << "</fieldset>";
  cout << "<input type=\"hidden\" name=\"a\" value=\"is\" />&nbsp;\n";
  cout << "</form>\n";
  cout << t_regFrm["requiredFields"];
  cout << t_regFrm["policiesNote"];
  cout << "<p>" << t_fill_if_pwchange << "</p>";
  cout << "</div>"; // well
}

/**
 * show_config_form_body shows the config form to be edited
 * TODO
 */
void investor_ui::show_config_form_body()
{//cout << "<script>$('#sandbox-container input').datepicker({format: \"yyyy-mm-dd\"});</script>";
  cout << "<br>\n";
  cout << "<div class=\"well\">";
//  cout << "<div class=\"form-control\">";
  cout << "\n<form class=\"" << ((oConfig.layout == '2')?"prefform":"") << "\" method=\"post\" action=\"" << oConfig.soft_url << "\">\n";
  cout << "<fieldset>\n";
  cout << "<ol>\n";
  
  cout << "<li><h3>" << t_iui_presstyle << "</h3></li>";
  
  // -- layout
  cout << "<li>\n";
  cout << "<label for=\"ly\">" << t_layout << "</label><select required name=\"ly\"><option value=\"1\"";
  if (oConfig.layout == '1') cout << " selected=\"\"";
  cout << ">" << t_classic_layout << "</option><option value=\"2\"";
  if (oConfig.layout == '2') cout << " selected=\"\"";
  cout << ">" << t_bootstrap_layout << "</option></select>";
  cout << "</li>";
  
  // -- char   font_combination   = '5';    ///< 1=Corben&Nobile, 2=Droid (Serif and Sans), d = default (non-google fonts), 3=Ubuntu+Sans, 4=Ubuntu+Vollkorn, 5=handwritten+sans, 6 = handrwitten titles+serif! (pref 3 and 5)
  cout << "<li>\n";
  cout << "<label for=\"fc\">" << t_fonts << "</label><select required name=\"fc\"><option value=\"1\"";
  if (oConfig.font_combination == '1') cout << " selected=\"\"";
  cout << ">Corben and Nobile</option>";
  cout << "<option value=\"2\"";
  if (oConfig.font_combination == '2') cout << " selected=\"\"";
  cout << ">Droid</option>";
  cout << "<option value=\"3\"";
  if (oConfig.font_combination == '3') cout << " selected=\"\"";
  cout << ">Ubuntu and Sans</option>";
  cout << "<option value=\"2\"";
  if (oConfig.font_combination == '4') cout << " selected=\"\"";
  cout << ">Ubuntu and Vollkorn</option>";
  cout << "<option value=\"5\"";
  if (oConfig.font_combination == '5') cout << " selected=\"\"";
  cout << ">Journal and default font</option>";
  cout << "<option value=\"6\"";
  if (oConfig.font_combination == '6') cout << " selected=\"\"";
  cout << ">Journal and Gentium</option>";
  cout << "<option value=\"7\"";
  if (oConfig.font_combination == '7') cout << " selected=\"\"";
  cout << ">Gentium and Gentium</option>";
  cout << "</select>";
  cout << "</li>";

  cout << "<li><h3>" << t_iui_content << "</h3></li>";
  cout << "<li><h4>" << capitalize(t_general) << "</h4></li>";  ///<implementation

  // -- language
  cout << "<li>\n";
  cout << "<label for=\"la\">" << t_language << "</label><select required name=\"la\"><option value=\"1\"";
  if (oConfig.language == '1') cout << " selected=\"\"";
  cout << ">English</option>";  ///TODO: languages selection
  //cout << "<option value=\"2\"";
  //if (oConfig.language == '2') cout << " selected=\"\"";
  //cout << ">Polish</option>";
  cout << "</select>";
  cout << "</li>";
  // -- show aside
  cout << "<li>\n";
  cout << "<label for=\"sa\">" << t_show_aside << "</label><select required name=\"sa\"><option value=\"1\"";
  if (oConfig.show_aside) cout << " selected=\"\"";
  cout << ">Yes</option>";
  cout << "<option value=\"2\"";
  if (!(oConfig.show_aside)) cout << " selected=\"\"";
  cout << ">No</option>";
  cout << "</select>";
  cout << "</li>";
  
  // -- const bool show_social     = false;
  cout << "<li>\n";
  cout << "<label for=\"ss\">" << t_show_social << "</label><select required name=\"ss\"><option value=\"1\"";
  if (oConfig.show_social) cout << " selected=\"\"";
  cout << ">Yes</option>";
  cout << "<option value=\"2\"";
  if (!(oConfig.show_social)) cout << " selected=\"\"";
  cout << ">No</option>";
  cout << "</select>";
  cout << "</li>";

  cout << "<li><h4>" << capitalize(t_techinfo) << "</h4></li>";  ///<implementation

  // -- merge_ER_vol
  cout << "<li>\n";
  cout << "<label for=\"mev\">" << t_merge_ER_vol << "</label><select required name=\"mev\"><option value=\"1\"";
  if (oConfig.merge_ER_vol) cout << " selected=\"\"";
  cout << ">Yes</option>";
  cout << "<option value=\"2\"";
  if (!(oConfig.merge_ER_vol)) cout << " selected=\"\"";
  cout << ">No</option>";
  cout << "</select>";
  cout << "</li>";
  
  // --   simul_show_table = false;  ///< true if we show the table of E[R] and vol in the simulation-overview
  cout << "<li>\n";
  cout << "<label for=\"sst\">" << t_simul_show_table << "</label><select required name=\"sst\"><option value=\"1\"";
  if (oConfig.simul_show_table) cout << " selected=\"\"";
  cout << ">Yes</option>";
  cout << "<option value=\"2\"";
  if (!(oConfig.simul_show_table)) cout << " selected=\"\"";
  cout << ">No</option>";
  cout << "</select>";
  cout << "</li>";

  cout << "<li><h4>" << capitalize(t_impl) << "</h4></li>";  ///<implementation
  // --   impl_nbr_months = 12;  ///< the number of months that the savings plan has to be presented in the implementation screen
  cout << "<li>\n"; 
  cout << "<label for=\"inm\">" << t_impl_nbr_months << "</label>";
  cout << "<input type=\"number\" min=\"0\" max=\"60\" name=\"inm\"  required size=\"1\"  value=\"" << oConfig.impl_nbr_months << "\">";
  cout << "</li>";
 
  
  cout << "<li><h3>Maths</h3></li>";
  //--------------------------------
  
  // --   risk_function
  cout << "<li>\n";
  cout << "<label for=\"rf\">" << t_risk_function << "</label><select required name=\"rf\"><option value=\"1\"";
  if (oConfig.risk_function == "VaR") cout << " selected=\"\"";
  cout << ">Value at Risk</option>";
//  cout << "<option value=\"2\"";
//  if (!(oConfig.simul_show_table)) cout << " selected=\"\"";
//  cout << ">No</option>";
  cout << "</select>";
  cout << "</li>";

  
  // -- closing
  cout << "</ol>\n";
  cout << "</fieldset>";
  cout << "<input type=\"hidden\" name=\"a\" value=\"ss\" />&nbsp;\n";
  cout << "<button class=\"btn btn-primary\" type=\"submit\" value=\"Submit\" id=\"save\">" << t_save << "</button>\n&nbsp;";
  cout << "<button type=\"reset\" value=\"reset\">" << t_reset << "</button>\n&nbsp;";
  cout << "</form>\n";
//  cout << "</div>";  // <div class="form-group">
  cout << "</div>"; // well
}

/**
 * parse_title_leftmenu
 */
inline void investor_ui::parse_title_leftmenu(string the_title)
{
  cout << "\n<h1>" << t_leftmenu_titles[the_title] << "</h1>\n";
}


/**
 * account_screen
 */
void investor_ui::account_screen()
{
  hh.header(investor_id);
  hh.show_toolBar("",get_full_name());
//  hh.aside(t_aside["register"]);
  parse_title_leftmenu("account");
  show_account_form_body();
  hh.footer("","account");
}

/**
 * config_screen
 */
void investor_ui::config_screen()
{
  hh.header(investor_id);
  hh.show_toolBar("",get_full_name());
  parse_title_leftmenu("config");
  hh.aside(t_aside["config"]);
  show_config_form_body();
  hh.footer("","config");
}

/**
 * show disclaimer
 */
void investor_ui::show_disclaimer()
{
  hh.header(investor_id);
  hh.show_toolBar("",get_full_name());
  hh.aside(t_aside["disclaimer"]);
  cout << t_disclaimer;
  hh.footer("","");
}

/**
 * register_exec
 *
 * executes the registration of a new user and if successful shows the asset-screen
 */
void investor_ui::register_exec()
{
  string uid, pwd, pwd1, fName, lName, currency, bdate, curr, simtill;
  bool success = true;

  uid      = cgi("email");
  pwd      = cgi("password");
  pwd1     = cgi("password1");
  fName    = cgi("first_name");
  lName    = cgi("last_name");
  curr     = cgi("currency");
  bdate    = cgi("bdate");
  simtill  = cgi("simtill");
#ifdef DEBUG
  debug_info += "<br>bdate: " + bdate;
#endif
//  form_iterator fvalue1 = cgi.getElement(varName);

  if (pwd == pwd1)
//  if (strcpm(pwd,pwd1) == 0)
  {
    if (set_user_name(uid) && set_first_name(fName) && set_last_name(lName) && set_password(pwd) && set_birth_date(bdate) && set_simulate_till_age(simtill) && set_currency(curr) && add_to_db())
    {
      investor_id = get_from_db(uid, pwd);  //changes the error_message
//      if (investor_id != 0) {cout << "Set-Cookie:iid=" << std::to_string(investor_id) << ";\n";}
    }
    else
    {
      success = false;
    }
  }
  else
  {
    error_message = error_message + t_errMsg["pwdsMatch"];
    error_message = error_message + "<li>pwd: " + pwd + ", pwd1: " + pwd1 + "</li>";
    success = false;
  }
  if (success)
  {
    hh.header(investor_id);
    hh.show_toolBar("goals",get_full_name());
//xxx      oGoal.list(investor_id, true);  // list existing and show input form for new
    show_goal_help_form_body();
    hh.aside(t_aside["goalInfo"]);
//xxx      hh.footer("inventory","goal");
    hh.footer("","goal_help");  ///xxx goal_help is not defined et TODO
  }
  else
  {
    hh.header(0);
    hh.show_toolBar("register");
    show_register_form_body();
    hh.aside(t_aside["registerFail"]);
    hh.footer("register","register");
  }
}

/**
 * account_save saves the account information
 *
 */
void investor_ui::account_save()
{
  string uid, pwdold, pwd, pwd1, fName, lName, currency, bdate, curr, simtill;
  bool success = true;

  uid      = cgi("email");
  pwdold   = cgi("password_old");
  pwd      = cgi("password");
  pwd1     = cgi("password1");
  fName    = cgi("first_name");
  lName    = cgi("last_name");
  curr     = cgi("currency");
  bdate    = cgi("bdate");
  simtill  = cgi("simtill");
#ifdef DEBUG
  debug_info += "<br>bdate: " + bdate;
#endif
//  form_iterator fvalue1 = cgi.getElement(varName);

  if (set_user_name(uid) && set_first_name(fName) && set_last_name(lName) && set_birth_date(bdate) && set_currency(curr) && set_simulate_till_age(simtill) && save())
  {
    investor_id = get_from_db(uid, pwd);  //changes the error_message
//      if (investor_id != 0) {cout << "Set-Cookie:iid=" << std::to_string(investor_id) << ";\n";}
  }
  else
  {
    success = false;
  }

  if (pwdold != "" && pwd == pwd1)
  {
    cout << "<br>PASSWORDCHANGE not implemented yet, sorry!";    //TODO
    /// change password!!!!!!!
    error_message = error_message + t_errMsg["pwdsMatch"];
    error_message = error_message + "<li>pwd: " + pwd + ", pwd1: " + pwd1 + "</li>";
    success = false;
  }
  if (success)
  {
    hh.header(investor_id);
    hh.show_toolBar("goals",get_full_name());
    oGoal.list(investor_id, true);  // list existing and show input form for new
    hh.aside(t_aside["welcomeBack1"] + get_full_name() + t_aside["welcomeBack1"]);
    hh.footer("goals","asset");
  }
  else
  {
    //show the account form again ...
    account_screen();
  }
}

/**
 * config_save saves the config information
 *
 */
void investor_ui::config_save()
{
  if (oConfig.load_from_env())
  {
    (void) oConfig.save_to_db(investor_id);
    std_message = std_message + "<p>Configuration saved successfully.</p>";
  }
  else
  {
   error_message = error_message + "<li>Failed to save this configuration Error#334</li>";
  }
  {
    //show the config form again ...
    config_screen();
  }
}


/* ***********************************************
 * show_login_form_body
 * ***********************************************
 */
void investor_ui::show_login_form_body()
{
  cout << "<h2>" << t_Login << "</h2>";
  cout << "<form class=\"loginform\" method=\"post\" action=\"" + oConfig.soft_url + "\">";
  cout << "<fieldset id=\"login_form\">\n";
  cout << "<ol>\n";
  cout << "<li>";
  cout << "<label for=\"email\">" << t_email << "</label><input type=\"email\" name=\"email\" autofocus=\"true\" required placeholder=\"boss@universe.org\">\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"password\">" << t_pwd << "</label><input type=\"password\" name=\"password\" >\n";
  cout << "</li>\n<li>";
  cout << "<button class=\"btn btn-primary btn-block\" type=\"submit\" value=\"Submit\">" << t_Login << "</button>";
  cout << "</li></ol>\n";
  cout << "<input type=\"hidden\" name=\"a\" value=\"le\" />\n";
  cout << "</fieldset>";
  cout << "</form>\n";
//  cout << "<p>(*) Required fields.</p>";
}


/* **********************************************
 * login_form
 *
 * **********************************************/
void investor_ui::login_form()
{
  hh.header(0);
  hh.show_toolBar("login");
  hh.aside(t_aside["login"]);
  show_login_form_body();
  hh.footer("login", "login");
}


/* ***********************************************
 * login_exec
 * ***********************************************
 */
void investor_ui::login_exec()
{
  string uid, pwd;
  error_message = "";         // clear the error messsage of this object
  uid = cgi("email");
  pwd = cgi("password");

  investor_id = get_from_db(uid, pwd);  //changes the error_message
  if (investor_id != 0)
  {
    hh.header(investor_id);
    login();
    hh.show_toolBar("personalize",get_full_name());
    personalize_form();
    hh.aside(t_aside["welcomeBack1"] + get_full_name() + t_aside["welcomeBack2"]);
    hh.footer("personalize","personalize");
  }
  else
  {
    hh.header(0);
    hh.show_toolBar("login");
    show_login_form_body();
    hh.footer("login", "login");
  }
}

/**
 * personalize_pref_table
 */
void investor_ui::personalize_pref_table()
{
  int i;
  this->load_preferences();  // loads the experience, knowledge and desirability (includes set_max_exposure)

  //cout << "<table width=\"100%\" class=\"prefTable\">";
  cout << "<tr><th>" << t_Asset_Class << "</th>"
           << "<th>" << t_Experience << "</th>"
	   << "<th>" << t_Knowledge << "</th>"
	   << "<th>" << t_Desirability << "</th>"
	   << "<th>" << t_Max_Exp << "</th></tr>";
  for(i=1; i <= NBR_ASSET_CLASSES; i++)
  {
    cout << "<tr>";
    cout << "<td>" << asset_class_names[i] << "</td>";
    cout << "<td><input type=\"number\" min=\"1\" max=\"5\" name=\"experience" << to_string(i) << "\"  required size=\"1\"  value=\"" << experience[i] << "\"></td>";
    cout << "<td><input type=\"number\" min=\"1\" max=\"5\" name=\"knowledge" << to_string(i) << "\"  required size=\"1\"  value=\"" << knowledge[i] << "\"></td>";
    cout << "<td><input type=\"number\" min=\"1\" max=\"5\" name=\"desirability" << to_string(i) << "\"  required size=\"1\"  value=\"" << desirability[i] << "\"></td>";
    cout << "<td>" << max_exposure[i] << "</td>"; //the limit in %
    cout << "</tr>";
  }
  // done byt the close-function: cout << "</table>";
}


/**
 * personalize_ER_table
 */
void investor_ui::personalize_ER_table()
{
  int ac;
//  cout << "<table width=\"100%\" class=\"prefTable\">";
  cout << "<tr><th>"<< t_Asset_Class << "</th><th>" << t_personalize["ER"]["theader"] << "</th><th></th></tr>";
  for(ac=1; ac <= NBR_ASSET_CLASSES; ac++)
  {
    cout << "<tr>";
    cout << "<td>" << asset_class_names[ac] << "</td>";
    cout << "<td><input step=\"0.1\" type=\"number\" min=\"-10\" max=\"25\" name=\"ER" << to_string(ac) << "\"  required size=\"1\"  value=\"" << round2str(ER[ac] * 100,1) << "\"></td><td>%</td>";
    cout << "</tr>";
  }
}

/**
 * personalize_vol_table
 */
void investor_ui::personalize_vol_table()
{
  int ac;
//  cout << "<table width=\"100%\" class=\"prefTable\">";
  cout << "<tr><th>" << t_Asset_Class << "</th><th>" << t_personalize["vol"]["theader"] << "</th><th></th></tr>";
  for(ac=1; ac <= NBR_ASSET_CLASSES; ac++)
  {
    cout << "<tr>";
    cout << "<td>" << asset_class_names[ac] << "</td>";
    cout << "<td><input step=\"0.1\" type=\"number\" min=\"0\" max=\"100\" name=\"vol" << to_string(ac) << "\"  required size=\"1\"  value=\"" << round2str(sqrt(covar[ac][ac]) * 100,1) << "\"></td><td>%</td>";
    cout << "</tr>";
  }
}

/**
 * personalize_ERvol_table
 */
void investor_ui::personalize_ERvol_table()
{
  int ac;
  cout << "<tr><th>" << t_Asset_Class << "</th>";
  cout << "<th>" << t_personalize["ER"]["theader"]  << "</th>";
  cout << "<th>" << t_personalize["vol"]["theader"] << "</th>";
  cout << "</tr>";
  for(ac=1; ac <= NBR_ASSET_CLASSES; ac++)
  {
    cout << "<tr>";
    cout << "<td>" << asset_class_names[ac] << "</td>";
    cout << "<td><input step=\"0.1\" type=\"number\" min=\"-10\" max=\"25\" name=\"ER" << to_string(ac) << "\"  required size=\"1\"  value=\"" << round2str(ER[ac] * 100,1) << "\">%</td>";
    cout << "<td><input step=\"0.1\" type=\"number\" min=\"0\" max=\"100\" name=\"vol" << to_string(ac) << "\"  required size=\"1\"  value=\"" << round2str(sqrt(covar[ac][ac]) * 100,1) << "\">%</td>";
    cout << "</tr>";
  }
}


/**
 * personalize_covar_table
 */
void investor_ui::personalize_covar_table()
{
  int ac_i, ac_j;
  float covar_ij;
//  cout << "<table width=\"100%\" class=\"covar\">";
  cout << "<tr><th></th>";
  for (ac_i=1; ac_i <= NBR_ASSET_CLASSES; ac_i++) cout << "<th>" << asset_class_names[ac_i] << "</th>";
  cout << "</tr>";
  for (ac_i=1; ac_i <= NBR_ASSET_CLASSES; ac_i++)
  {
    cout << "<tr>";
    cout << "<th>" << asset_class_names[ac_i] << "</th>";
    for(ac_j=1; ac_j <= NBR_ASSET_CLASSES; ac_j++)
    {
      //cout << "<covar[" << ac_i << ", " << ac_j << "] = " << covar[ac_i][ac_j];
      if (covar[ac_i][ac_i] != 0 && covar[ac_j][ac_j] != 0)
      {
        covar_ij = covar[ac_i][ac_j] / (sqrt(covar[ac_i][ac_i] * covar[ac_j][ac_j]));
      }
      else
      {
	covar_ij = 0;
	error_message = error_message + "<li>ERRNO200: incorrect covar matrix</li>";
      }
      cout << "<td>" << "<input "  << ((ac_i <= ac_j)?"disabled":"") << " step=\"1\" type=\"number\" min=\"-100\" max=\"100\" name=\"corr" << add0(ac_i)<< add0(ac_j) << "\"  required size=\"1\"  value=\"" << round2str(covar_ij * 100.0, 0) << "\"></td>";
    }
    cout << "</tr>";
  }
}


/**
 * personalize_form
 */
void investor_ui::personalize_form()
{
  
  asset_class_names = oAssetClass.get_assetList(); // asset_class_names is a variable of the investor class
  init_personalize();
  //cout << t_personalize1;
  
  cout << "<div class=\"panel-group\" id=\"accordion2\">";
  
  parse_form_open_personalize("general");
  cout << "<tr>\n";
  
  
  cout << "<td><label for=\"currency\">" << t_currency << "*</label></td><td>" << oCurrency.dropDown_currency(currency,true) << "</td><td>" <<  t_info_curr <<"</td>\n</tr>";
  cout << "<tr><td><label for=\"bdate\">" << t_b_date << "*</label></td><td><input class=\"datepicker\" data-date-format=\"yyyy-mm-dd\"  data-date-viewmode=\"years\" required placeholder=\"yyyy-mm-dd\" title=\"" << t_b_date << "\" name=\"bdate\"  value=\"" << tm2DateStr(birth_date) << "\"></td><td>" << t_info_bdate << ".</td>\n</tr>";
  
  cout << "<script>$('.datepicker').datepicker()</script>";
  
  cout << "<tr><td><label for=\"simtill\">" << t_sim_till << "*</label></td><td><input type=\"number\" required placeholder=\"110\" title=\"" << t_sim_till << "\" name=\"simtill\" value=\"" << simulate_till_age << "\" ></td><td>" << t_info_simtill << "</td></tr>";
  parse_form_close_personalize("general", false);
/*
 *moved to extra info:
  cout << t_personalize_concepts;
  cout << t_personalize_scoring;
  */
  parse_form_open_personalize("prefs");
  personalize_pref_table();
  parse_form_close_personalize("prefs", false);

//  cout << t_regFrm["requiredFields"];
  this->load_ER(this->investor_id);     // loads the this->ER map
  this->load_covar(this->investor_id);  // loads the this->coavar map of maps
  
  if (oConfig.merge_ER_vol)
  {
    parse_form_open_personalize("ERvol");
    personalize_ERvol_table();
    parse_form_close_personalize("ERvol");
  }
  else
  {
    parse_form_open_personalize("ER");
    personalize_ER_table();
    parse_form_close_personalize("ER");
    

    parse_form_open_personalize("vol");
    personalize_vol_table();
    parse_form_close_personalize("vol");
    }
   
  parse_form_open_personalize("corr");
  personalize_covar_table();
  parse_form_close_personalize("corr");
 
  cout << "</div>";  // the accordion2
  cout << "<br clear=\"all\">";
}

/**
 * parse_form_open_personalize
 */
void investor_ui::parse_form_open_personalize(string the_content)
{
  cout << "\n<div class=\"panel panel-default\">";
  cout << "\n<div class=\"panel-heading\">";
  cout <<   "<a  data-toggle=\"collapse\" data-parent=\"#accordion2\" data-target=\"#collapse" << the_content << "\">";
  cout << "<h2 class=\"cnt\">" << t_personalize[the_content]["title"] << "&nbsp;<span class=\"glyphicon glyphicon-triangle-bottom\"></span></h2></a>";
  cout <<   "</div>";
  cout << "\n<div id=\"collapse" << the_content <<"\" class=\"panel-collapse collapse\">";
  cout <<   "\n<div class=\"panel-body\">";
  switch (oConfig.layout)
  {
    case '1' :
       cout << t_personalize[the_content]["info"];
       break;
    case '2' :
//       cout << t_personalize[the_content]["info"];
        bs_modal(t_show_extra_info, t_personalize[the_content]["info"], "modal" + the_content);
        break;
    default:
     cout << t_personalize[the_content]["info"];
  }
  cout << "\n<form method=\"post\" action=\"" + oConfig.soft_url + "\">\n";
  cout << "<fieldset>\n";
  cout << "\n<table class=\"" << the_content << "\">";  
}


/**
 * parse_form_close_personalize
 */
void investor_ui::parse_form_close_personalize(string the_content, bool show_reload)
{ 
  cout << "</table>";
  cout << "<button class=\"btn btn-primary\" type=\"submit\" name =\"a\" value=\"ps\">Save " << t_personalize[the_content]["content"] << "</button>\n&nbsp;";
  cout << "<button class=\"btn btn-primary\" type=\"reset\" value=\"reset\">" << t_reset << "</button>\n&nbsp;";
  if (show_reload) cout << "<button class=\"btn btn-primary\" type=\"submit\" name =\"a\" value=\"" << "r" << the_content << "\">" << t_reload << " " << t_personalize[the_content]["content"] << "</button>\n&nbsp;";
    //cout << button_to("r" + the_content, t_reload + " " + t_personalize[the_content]["content"], 's');
  cout << "</fieldset>";
//  cout << "<input type=\"hidden\" name=\"a\" value=\"ps\" />&nbsp;\n";
  cout << "<input type=\"hidden\" name=\"content\" value=\"" << the_content << "\" />&nbsp;\n";
  cout << "<input type=\"hidden\" name=\"uid\" value=\"" << investor_id << "\" />&nbsp;\n";
  cout << "</form>\n";
  cout << "<p><a  data-toggle=\"collapse\" data-parent=\"#accordion2\" data-target=\"#collapse" + the_content + "\">";
  if (oConfig.layout == '2') cout << t_collapse; // in layout 1, this collapse does not work -> don't show
  cout << "&nbsp;<span class=\"glyphicon glyphicon-triangle-top\"></span></a></p>";
  cout << "</div></div></div>" << endl;  
}


/**
 * personalize_screen
 */
void investor_ui::personalize_screen()
{
  hh.header(investor_id);
  hh.show_toolBar("personalize",get_full_name());
  hh.aside(t_aside["personalize"]);
  personalize_form();
  hh.footer("personalize","personalize");
}

/**
 * personalize_save
 */
void investor_ui::personalize_save()
{
  ///std_message, error_message
  
  string the_content = cgi("content");  // the content that is being updated
    //hh.header(investor_id);
  if (the_content == "general")    {personalize_set_general(); save_preferences();}
  else if (the_content == "prefs") {personalize_set_prefs();   save_preferences();}
  else if (the_content == "ER")    {personalize_set_ER();      save_ER(this->investor_id);}
  else if (the_content == "vol")   {personalize_set_vol();     save_covar(this->investor_id);}
  else if (the_content == "ERvol") // in case ER and vol were presented in one table
  {
    personalize_set_ER();
    personalize_set_vol();     
    save_ER(this->investor_id);
    save_covar(this->investor_id);
  }
  else if (the_content == "corr")  {personalize_set_corr();    save_covar(this->investor_id);}

  set_max_exposure();   // to have them ready   
  // if relevant show an error message and show the screeen again
  personalize_screen();
}

/**
 * personalize_set_general
 */
void investor_ui::personalize_set_general()
{
  string s, uid, currency, bdate, curr, simtill, ac;

  // process the general information
  uid      = cgi("uid");
  curr     = cgi("currency");
  bdate    = cgi("bdate");
  simtill  = cgi("simtill");

  if (set_birth_date(bdate) && set_currency(curr) && set_simulate_till_age(simtill) && save())
  { 
//    investor_id =  load_from_db(uid);
  }    
  else
  {
    error_message = error_message + "<li>I failed to save essential user information, please contact an administrator -- #ErrNo009</li>";
  }
}


/**
 * personalize_set_general
 */
void investor_ui::personalize_set_prefs()
{
  string s, ac;
  int i;

  // process the asset allocation related information
  for(i=1; i <= NBR_ASSET_CLASSES; i++)
  {
    ac = to_string(i);
    s  = cgi("experience"   + ac);
    set_scale("experience",  i, atoi(s.c_str()));
    s  = cgi("knowledge"    + ac);
    set_scale("knowledge",   i, atoi(s.c_str()));
    s  = cgi("desirability" + ac);
    set_scale("desirability",i, atoi(s.c_str()));
  }
}

/**
 * personalize_set_ER
 */
void investor_ui::personalize_set_ER()
{
  int ac;
  for (ac=1; ac <= NBR_ASSET_CLASSES; ac++)
  {
    ER[ac] = atof((cgi("ER" + to_string(ac))).c_str()) / 100;
  }
}

/**
 * personalize_set_vol
 */
void investor_ui::personalize_set_vol()
{
  load_covar(investor_id); // load all the values and overwrite in the next lines a few
  int ac;
  for (ac=1; ac <= NBR_ASSET_CLASSES; ac++)
  {
    covar[ac][ac] = pow(atof((cgi("vol" + to_string(ac))).c_str()) / 100, 2);
  }
}

/**
 * personalize_set_corr
 */
void investor_ui::personalize_set_corr()
{
  load_covar(investor_id);  // needed because we need the volatilities
  int ac_i, ac_j;
  for (ac_i=1; ac_i <= NBR_ASSET_CLASSES; ac_i++)
  {
    for (ac_j=1; ac_j <= NBR_ASSET_CLASSES; ac_j++)
    {
      if (ac_i > ac_j) 
      {
	covar[ac_i][ac_j] = covar[ac_j][ac_i] = atof((cgi("corr" + add0(ac_i) + add0(ac_j))).c_str()) / 100 * sqrt(covar[ac_i][ac_i] * covar[ac_j][ac_j]);
	//cout << "<br>CGI: " << cgi("corr" + add0(ac_i) + add0(ac_j)) << "  | covar[" << ac_i << "][" << ac_j << "] = " << covar[ac_i][ac_j] << "  | covar_ii " << covar[ac_i][ac_i];
      }
    }
  }
}

/**
 * personalize_reload
 * 
 * reloads for the investor the system defaults of ER, vol and/or corr
 */
void investor_ui::personalize_reload(string action)
{
  if      (action == "rER") reload_ER(investor_id);
  else if (action == "rvol") reload_covar(investor_id, 'v');
  else if (action == "rERvol") 
  {
    reload_ER(investor_id);
    reload_covar(investor_id, 'v');
  }
  else if (action == "rcorr") reload_covar(investor_id, 'c');
  else 
  {
    error_message = error_message + "<li>unexpected action passed to reload -- Error Number ER656</li>";
  }
  personalize_screen();
//  error_message = error_message + "<LI>action=" + action + "</li>";
}



/**
 * asset_list
 *
 */
void investor_ui::asset_list()
{
  hh.header(investor_id);
  hh.show_toolBar("inventory",get_full_name());
  cout << "<div class=\"clearBoth\">\n";
  oAsset.list(investor_id, true);  // list existing ans show input form for new
  cout << "</div>\n";
  hh.aside(t_aside["asset"]);
  hh.footer("inventory","cash_flow");
}

/**
 * asset_add
 *
 */
void investor_ui::asset_add()
{
  bool success = false;
  if (oAsset.load_fromEnv()) {success = oAsset.save();}
  if (success)
    {
    std_message = std_message + "<p class=\"markup\">" + t_iui_newasset1 +  oAsset.tbl[3].get_sValue() + t_iui_newasset2 + "</p>";
    ////New asset, \"" + oAsset.tbl[2].get_sValue() + "\", successfully added.
    }
  hh.header(investor_id);
  hh.show_toolBar("inventory",get_full_name());
  oAsset.list(investor_id);
  hh.footer("inventory","asset");
}

/**
 * asset_edit
 *
 */
void investor_ui::asset_edit()
{
  oAsset.load_fromEnv();

  hh.header(investor_id);
  hh.show_toolBar("inventory",get_full_name());

  if (oAsset.exists())
    {
    oAsset.load_fromDB();
    oAsset.show_edit_form(investor_id, true);
    }

  hh.footer("inventory","asset");
}

/**
 * asset_Save
 */
void investor_ui::asset_save()
{
  if (oAsset.load_fromEnv() &&  oAsset.save())
    {
    std_message = std_message + "<p class=\"markup\">" + t_iui_assetchng1 + oAsset.tbl[3].get_sValue() + t_iui_assetchng2 + "</p>";
    }
  hh.header(investor_id);
  hh.show_toolBar("inventory",get_full_name());
  oAsset.list(investor_id, true);
  hh.footer("inventory","asset");
}


/**
 * asset_delete
 *
 */
void investor_ui::asset_delete()
{
  string aid  = cgi("aid");
  if (oAsset.load_fromEnv() && oAsset.delete_bona())
    {
       std_message = std_message + "<p class=\"markup\">" + t_iui_assetdel1 +  aid + t_iui_assetdel2 + ".</p>";
    }
  hh.header(investor_id);
  hh.show_toolBar("inventory",get_full_name());
  oAsset.list(investor_id, true);
  hh.footer("inventory","asset");
}


/**
 * goal_list
*/
void investor_ui::goal_list()
{
  hh.header(investor_id);
  hh.show_toolBar("goals",get_full_name());
  cout << "<div class=\"clearBoth\">\n";
  oGoal.list(investor_id, true);  ///< list existing and show input form for new items
  cout << "</div>\n";
  hh.aside(t_aside["goalInfo"]);
  hh.footer("goals","goal");
}


/* ***********************************************
 * goal_add
 * ***********************************************
 */
void investor_ui::goal_add()
//cgicc::Cgicc &formData
{
  bool success = false;
  if (oGoal.load_fromEnv()) {success = oGoal.save();}
  if (success)
    {
    std_message = std_message + "<p class=\"markup\">" + t_iui_goalnew1 + oGoal.tbl[3].get_sValue() + t_iui_goalnew2 + "</p>";
    }
    else
    {
      //TODO
    }
  hh.header(investor_id);
  hh.show_toolBar("goals",get_full_name());
  oGoal.list(investor_id);
  hh.footer("goals","goal");
}


/* ***********************************************
 * goal_edit
 * ***********************************************
 */
void investor_ui::goal_edit()
{
  oGoal.load_fromEnv();

  hh.header(investor_id);
  hh.show_toolBar("goals",get_full_name());

  if (oGoal.exists())
    {
    oGoal.load_fromDB();
    oGoal.show_edit_form(investor_id, true);
    }

  hh.footer("goals","goal");
}

/* ***********************************************
 * goale_Save
 * ***********************************************
 */
void investor_ui::goal_save()
{
  if (oGoal.load_fromEnv() &&  oGoal.save())
    {
    std_message = std_message + "<p class=\"markup\">" + t_iui_goalsave1 + oGoal.tbl[3].get_sValue() + t_iui_goalsave2 + "</p>";
    }
  hh.header(investor_id);
  hh.show_toolBar("goals",get_full_name());
  oGoal.list(investor_id, true);
  hh.footer("goals","goal");
}

/* ***********************************************
 * goal_delete
 * ***********************************************
 */
void investor_ui::goal_delete()
{
  hh.header(investor_id);
  string gid  = cgi("gid");
    if (oGoal.load_fromEnv() && oGoal.delete_bona())

    {
       cout << "<p class=\"markup\">" << t_iui_goaldel1 << gid << t_iui_goaldel2 << "</p>";
    }
  hh.show_toolBar("goals",get_full_name());
  oGoal.list(investor_id, true);
  hh.footer("goals","goal");
}


/* **********************************************
 * cash_flow_list  ***********************************
 * **********************************************
 * **********************************************/
void investor_ui::cash_flow_list()
{
  hh.header(investor_id);
  hh.show_toolBar("cfs",get_full_name());
  cout << "<div class=\"clearBoth\">\n";
  oCF.list(investor_id, true);  // list existing ans show input form for new
  cout << "</div>\n";
  hh.aside(t_aside["cash_flowInfo"]);
  hh.footer("cfs","cash_flow");
}


/* ***********************************************
 * cash_flow_add
 * ***********************************************
 */
void investor_ui::cash_flow_add()
//cgicc::Cgicc &formData
{
  bool success = false;
  if (oCF.load_fromEnv()) {success = oCF.save();}
  if (success)
    {
    std_message = std_message + "<p class=\"markup\">" + t_iui_cfadd1 + oCF.tbl[3].get_sValue() + t_iui_cfadd2 + "</p>";
    }

  hh.header(investor_id);
  hh.show_toolBar("cfs",get_full_name());
  oCF.list(investor_id);
  hh.footer("cfs","cash_flow");
}


/* ***********************************************
 * cash_flow_edit
 * ***********************************************
 */
void investor_ui::cash_flow_edit()
{
  oCF.load_fromEnv();

  hh.header(investor_id);
  hh.show_toolBar("cfs",get_full_name());

  if (oCF.exists())
    {
    oCF.load_fromDB();
    oCF.show_edit_form(investor_id, true);
    }

  hh.footer("cfs","cash_flow");
}

/* ***********************************************
 * cash_flowe_Save
 * ***********************************************
 */
void investor_ui::cash_flow_save()
{
  if (oCF.load_fromEnv() &&  oCF.save())
    {
    std_message = std_message + "<p class=\"markup\">" + t_iui_cfsave1 + oCF.tbl[3].get_sValue() + t_iui_cfsave2 + "</p>";
    }
  hh.header(investor_id);
  hh.show_toolBar("cfs",get_full_name());
  oCF.list(investor_id, true);
  hh.footer("cfs","cash_flow");
}

/* ***********************************************
 * cash_flow_delete
 * ***********************************************
 */
void investor_ui::cash_flow_delete()
{
  string cid  = cgi("cid");
//  if (oCF.load_fromEnv() && oCF.load_fromDB() &&  oCF.delete_bona())
    if (oCF.load_fromEnv() &&  oCF.delete_bona())
    {
       std_message = std_message + "<p class=\"markup\">" + t_iui_cfdel1 + oCF.tbl[1].get_sValue() + t_iui_cfdel2 + "</p>";
    }

  hh.header(investor_id);
  hh.show_toolBar("cfs",get_full_name());
  oCF.list(investor_id, true);
  hh.footer("cfs","cash_flow");
}

/*************************************************************************************/
/**
 * the set functions that follow here could be defined within the investor class, however they are only used in the user interface, so no need to load them for the simulation for example
 */

/* ******************************************************
 *   bool set_user_name(string s);
 *
 * ******************************************************
 */
bool investor_ui::set_user_name(const std::string& s) {
  bool rc = true;
  if (s.length() < 4)
  {
    rc = false;
    error_message = error_message + "<li>user_name is too short (at least 4 characters required)</li>";
  }
   /* TODO:  check if it is a valid email address *
    */
  if (rc) {user_name = s;}
  return rc;
}

/* ******************************************************
 *   bool set_first_name(const std::string& s);
 *
 * ******************************************************
 */
bool investor_ui::set_first_name(const std::string& s) {
  bool rc = true;
  if (s.length() < 2)
  {
    rc = false;
    error_message = error_message + "<li>first_name is too short (at least 2 characters required)</li>";
  }
  if (rc) {first_name = s;}
  return rc;
}
/* ******************************************************
 *   bool set_last_name(const std::string& s);
 *
 * ******************************************************
 */
bool investor_ui::set_last_name(const std::string& s) {
  bool rc = true;
  if (s.length() < 2)
  {
    rc = false;
    error_message = error_message + "<li>last_name is too short (at least 2 characters required)</li>";
  }
  if (rc) {last_name = s;}
  return rc;
}
/* ******************************************************
 *   bool set_password(const std::string& s);
 *
 * ******************************************************
 */
bool investor_ui::set_password(const std::string& s) {
  bool rc = true;
  if (s.length() < 4)
  {
    rc = false;
    error_message = error_message + "<li>password is too short (at least 4 characters required)</li>";
  }
  if (rc) {password = s;}
  return rc;
}

/**
 *   bool set_currency(const std::string& s);
 * 
 * sets the currency
 */
bool investor_ui::set_currency(const std::string& s) {
  bool rc;
  if (oCurrency.set_curr(s))  //this returns true if the currency exists
  {
    this->currency = s;
    rc = true;
  }
  else
  {
    rc = false;
    error_message = error_message + "<li>not a valid currency</li>";
  }
  return rc;
}


/**
 *   bool set_investor_id (const std::string& s);
 *
 * sets the investor id in the object for an EXISTING user
 */
bool investor_ui::set_investor_id(const std::string& s) {
  int a = atoi(s.c_str());
  bool rc = true;

  if (this->exists(a))
  {
    investor_id = a;
  }
  else
  {
    rc = false;
    error_message = error_message + "<li>Sorry, invalid user</li>";
    investor_id = 0;
  }
  return rc;
}

/**
 *   bool set_birth_date(string s);
 * */
bool investor_ui::set_birth_date(const std::string& s)
{
  bool rc = true;
  if (!is_valid_dateStr(s))
  {
    rc = false;
    error_message = error_message + "<li>invalid birth_date:" + s + "</li>";
  }
//  cout << "["  << s <<  "]";
  if (rc) {dateStr2tm(s, &birth_date);}
  return rc;
}

/**
 *   bool set_simulate_till_age(string s);
 *
 */
bool investor_ui::set_simulate_till_age(const std::string& s)
{
  bool  rc = true;
  float sim_till = atof(s.c_str());
  if (sim_till <= age(0) + MIN_YEARS_TO_SIMULATE) 
  {
    rc = false;
    error_message = error_message + "<li>\"" + t_sim_till + "\" should be higher than your current age + " + to_string(MIN_YEARS_TO_SIMULATE) + " years!</li>";
  }
  simulate_till_age = (rc) ? (int)round(sim_till) : SIMULATE_TILL_DEFAULT;
  return rc;
}

/**
 * is_logged_in returns true if the user is logged in
 */
bool investor_ui::is_logged_in()
{
  std::string s;
  bool rc = false;
  // first prune all users that should be logged-out!
  s = "UPDATE " + oConfig.tbl_prefix + "_investors SET is_logged_in = 0 WHERE TIMESTAMPDIFF(MINUTE, last_activity_at, CURRENT_TIMESTAMP()) > 30;";
  if (db.runSQL(s)) {} else {error_message = error_message + "<li>Please contact us.</li>";}

  // then check if this particular user is logged in
  s = "SELECT is_logged_in FROM " + oConfig.tbl_prefix + "_investors WHERE investor_id = " + std::to_string(investor_id) + ";";
  db.res = db.stmt->executeQuery(s);
  while (db.res->next())
  {
    if (db.res->getString("is_logged_in") == "1") {rc = true;} else {rc = false;}
  }
  return rc;
}

/**
 * logout logs out the currently logged in user then loads the home screen
 */
void investor_ui::logout()
{
  std::string s;
  // first prune all users that should be logged-out!
  s = "UPDATE " + oConfig.tbl_prefix + "_investors SET is_logged_in = 0 WHERE investor_id = " + to_string(investor_id) + ";";
  cout << s;
  if (db.runSQL(s)) {} else {error_message = error_message + "<li>Please contact us, and provide the code \"i_ui::lo\".</li>";}
  home_screen();
}

bool investor_ui::set_investor_id_fromEnv()
{
  const CgiEnvironment& env = cgi.getEnvironment(); //  const_form_iterator name = cgi.getElement("name"); //  const_form_iterator value = cgi.getElement("value");
  const_cookie_iterator iter;
  bool rc = false;

  for(iter = env.getCookieList().begin(); iter != env.getCookieList().end(); ++iter)
  {if (iter->getName() == "iid") {rc = set_investor_id(iter->getValue());}}

#ifdef DEBUG
    debug_info = debug_info +  "investor_id (from cookie) = " + to_string(investor_id) + "<br/>";
#endif

  if (!(is_logged_in()))
  {
    investor_id = 0;
#ifdef DEBUG
    debug_info = debug_info + "user is not logged in<br/>";
#endif
  }
  return rc;
}


/**
 * login
 * 
 * executes the login of the user (updates the table " + oConfig.tbl_prefix + "_investors and adds the information that the user is logged in
 */
void investor_ui::login()
{
  std::string s;
  s = "UPDATE " + oConfig.tbl_prefix + "_investors SET is_logged_in = 1, last_login_at = NOW() , last_activity_at = NOW() WHERE investor_id=" + std::to_string(investor_id) + ";";
  if (db.runSQL(s)) {} else {error_message = error_message + "<li>Please contact us - login error.</li>";}   
}


  
/**
 * update_last_activity_at
 * 
 * updates the information in the database when the user had his/her last last_activity
 */
void investor_ui::update_last_activity_at()
{
  std::string s;
  s = "UPDATE " + oConfig.tbl_prefix + "_investors SET is_logged_in = 1, last_activity_at = NOW() WHERE investor_id=" + std::to_string(investor_id) + ";";
  if (db.runSQL(s)) {} else {error_message = error_message + "<li>Please contact us - login error.</li>";} }


/**
 * parse_goal_box
 * 
 * g = the goal number
 */
void investor_ui::parse_goal_box(investment_problem * oInvProbl, int g, string s_var, string s_desc)
{
  string color_box = (goal_type_i2s[oInvProbl->goalZ[g].goal_type] == "unallocated") ? "greyBox" : hh.get_box_color_class(oInvProbl->goalZ[g].color);
  
  string goal_title = "<h3 class=\"" + color_box + "\">" + to_string(g) + ". " + oInvProbl->goalZ[g].description + "&nbsp;<span class=\"glyphicon glyphicon-triangle-bottom\"></span></h3>";
  cout << hh.collapse_open("goalsAccordion", goal_title, g, false, true, "soft-" + color_box);
 
  //  string collapse_open(string parent_id, string title, int nbr, bool add_triangle = true, bool is_open = true, string xtra_body_class = "");

  
  /* switch (oConfig.layout)
  {
    case '2' :
      
      
      cout << "\n<div class=\"panel panel-default\">";
      cout << "\n<div class=\"panel-heading\">";
      cout <<   "<a  data-toggle=\"collapse\" data-parent=\"#accordion2\" data-target=\"#collapse" << g << "\">";
      
      
      
      cout << "<h3 class=\"";
      hh.cout_box_color(oInvProbl->goalZ[g].color);
      cout << "\">" << oInvProbl->goalZ[g].description << "&nbsp;<span class=\"glyphicon glyphicon-triangle-bottom\"></span></h3></a>";
      cout <<   "</div>";
      cout << "\n<div id=\"collapse" << g <<"\" class=\"panel-collapse collapse in\">"; ///< note the "in": the jqplot chart won't render in hidden div's :-(
      cout <<   "\n<div class=\"panel-body\">";
      break;
    case '1':
    default :
      cout << "<div class=\"alert alert-info\">";
      cout << "<div class=\"";
      hh.cout_box_color(oInvProbl->goalZ[g].color);
      cout << "\">";
      cout << "<h4>" << g << ". " << oInvProbl->goalZ[g].description << "</h4> ";
      cout << "</div>";
  }*/
      std::cout.precision(2);
      cout << "<ul>";
      // -- description
      cout << "<li><b>description</b>:" << oInvProbl->goalZ[g] << "</li>";

      if (oInvProbl->goalZ[g].realization_monthNbr < 0)
      {
	cout << "<li>" << t_iui_goalpast << "</li>";
      }
      else
      {
	// -- benchmark
	cout << "<li><b>" << t_iui_benchmark << " </b>:<br>";
	plot_asset_composition(oInvProbl->goalZ[g].benchmark, g);
	cout <<"</li>";
	
	// -- savings plan
	cout << "<li><b>" << t_iui_savingplan << "</b>: ";
	parse_savings_plan(oInvProbl, g);
	cout <<"</li>";
  //----cout << "</div>" ; continue;

	// -- plot
//	if (oInvProbl->goalZ[g].goal_type != goal_type_s2i["unallocated"]) 
//	{
	  cout << "<li><b>" << t_iui_plot << "</b>";
	  oInvProbl->javaGraph(g, s_var, s_desc);
//	}
  //-->      }

	// -- remarks
	cout << "<li><b>" << t_iui_remarks << "</b>: ";
	cout << oInvProbl->goalZ[g].remarks;
	cout <<"</li>";

      }	
      cout << "</ul>";
      
    cout << hh.collapse_close("goalsAccordion", g);
   // cout << "<script class=\"code\" type=\"text/javascript\">$(document).ready(function(){$('.collapse" << g << "').collapse('hide');})</scripts>";
/*      switch (oConfig.layout)
      {
	case '2' :
         cout << "</div></div></div>";
	 break;
	case '1' :
	default :
	  cout << "</div>";
      }*/

}

  
  
/**
 * feedback
 *
 * provides the feedback about the goals, risks savings plans, etc.
 */
void investor_ui::feedback()
{
  int g, solve_result = 0;
//  load_from_db(to_string(investor_id));
  
  investment_problem oInvestmentProbl(this->investor_id);

  try 
  {
    solve_result = oInvestmentProbl.solve();
  }
  catch (int e)
  {
   #ifdef DEBUG
    cout << "# error in investment_problem.solve(): " << __FILE__ << "(" << __FUNCTION__
                  << ") on line " << to_string(__LINE__) << "<br># ERR: " << e;
   #endif
  } 
  if (solve_result == 1) ///< the investment problem could be solved
  {
    hh.header(investor_id, true, true);  // true as second param adds the javascript to hide/show the plans
                                         // true as third param adds the jqPolt sources
    hh.show_toolBar("feedback",get_full_name());   
    hh.aside(t_aside["feedback"]);  
    cout << this->parse_user_info(true);
    cout << "<div class=\"panel-group\" id=\"goalsAccordion\">";
      for (g = 1; g <= oInvestmentProbl.get_nbr_goals(); g++)
      {
	parse_goal_box(&oInvestmentProbl, g);
      } // for loop per goal
    cout << "</div>"; // goalsAccordion    
    show_total_portfolio(&oInvestmentProbl);
    hh.footer("feedback","feedback");
  }
  else if (solve_result == 2) ///< there were no goals!
  {
    goal_list();
  }
  else if (solve_result == 3) ///< there were no assets!
  {
    asset_list();
  }
  else 
  {
    goal_list();
  }
}

void investor_ui::show_implementation(investment_problem * oInvestmentProbl)
{
  int m, g;
  float total_portf = 0;

  hh.header(investor_id, true, true);  // true as second param adds the javascript to hide/show the plans
                                       // true as third param adds the jqPolt sources
  hh.show_toolBar("implementation",get_full_name());
  hh.aside(t_aside["implementation"]);
  cout << this->parse_user_info(true);
  
//  cout << "<h2>" << t_iui_imp_t1job << "</h2>";
  cout << t_iui_imp_jobathand;
  cout << "<h2 class=\"cnt\">" << t_iui_imp_t2portf << "</h2>";
  plot_total_portfolio_ac(oInvestmentProbl, 1);
  
  cout << "<h3 class=\"cnt\">" << t_iui_imp_t21simple << "</h3>";  ///< buy the std_portfolios
 // cout << "<div class=\"panel-group\" id=\"goalsAccordion\">";
    cout << "<p>" << t_iui_imp_stdgoals << "</p>";
    cout << "<table>";
    cout << "<tr><th>#</th><th>" << capitalize(t_goal) << "</th><th>" << capitalize(t_std_portf) << "</th><th>" << capitalize(t_amount) << "</th></tr>";
  for (g = 1; g <= oInvestmentProbl->get_nbr_goals(); g++)
  {
//    parse_goal_box(&oInvestmentProbl, g);
    cout << "<tr>";
    cout <<     "<td>" << g << "</td>";
    cout <<     "<td>" << oInvestmentProbl->goalZ[g].description << "</td>";
    cout <<     "<td>" << oInvestmentProbl->portfolios[oInvestmentProbl->goalZ[g].optimal_portf].description << "</td>";
    cout <<     "<td>" << curr_format(oInvestmentProbl->goalZ[g].saving_plan[0], oInvestmentProbl->goalZ[g].currency) << "</td>";
    cout <<     "</tr>";
    total_portf+= oInvestmentProbl->goalZ[g].saving_plan[0];
  } // for loop per goal
//  cout << "</div>"; // goalsAccordion
    //TODO: make next lines multi-currency!!
    cout << "<tr><td></td><td></td><td>" << t_total << "</td><td><b>" << curr_format(total_portf, oInvestmentProbl->currency) <<  "</b></td></tr>";
    cout << "</table>";

  cout << "<h3 class=\"cnt\">" << t_iui_imp_t22getit << "</h3>";
  cout << "<p>Contact ...</p>";
/*  
  cout << "<h4>" << t_iui_imp_t221precise << "</h4>";
  cout << "<h4>" << t_iui_imp_t222mintr << "</h4>";
  */
  if (oConfig.impl_nbr_months > 0)
  {
    cout << "<h2 class=\"cnt\">" << t_iui_imp_t3savings << "</h2>";  ///< the savingsPlan
	cout << "<table>";
	cout << "<tr><th>month</th><th>goal#</th><th>" << capitalize(t_goal) << "</th><th>" << capitalize(t_std_portf) << "</th><th>" << capitalize(t_amount) << "</th></tr>";
    for (m = 1; m <= oConfig.impl_nbr_months; m++)
    {
      cout <<     "<tr><td><b><u>" << months2yms(m) << ": " << tm2DateStr(get_tm(m)) << "</u>&nbsp;" << "" << "</b></td><td></td><td></td><td></td><td></td></tr>";

      for (g = 1; g <= oInvestmentProbl->get_nbr_goals(); g++)
      {
    //    parse_goal_box(&oInvestmentProbl, g);
	cout << "<tr>";
	cout <<     "<td></td>";
	cout <<     "<td>" << g << "</td>";
	cout <<     "<td>" << oInvestmentProbl->goalZ[g].description << "</td>";
	cout <<     "<td>" << oInvestmentProbl->portfolios[oInvestmentProbl->goalZ[g].optimal_portf].description << "</td>";
	cout <<     "<td>" << curr_format(oInvestmentProbl->goalZ[g].saving_plan[m], oInvestmentProbl->goalZ[g].currency) << "</td>";
	cout <<     "</tr>";
  //      total_portf+= oInvestmentProbl->goalZ[g].saving_plan[m];
      } // for loop per goal
    //  cout << "</div>"; // goalsAccordion
	//TODO: make next lines multi-currency!!
    }
  
  //  cout << "<tr><td></td><td></td><td>" << t_total << "</td><td><b>" << total_portf << "&nbsp;" << oInvestmentProbl->currency <<  "</b></td></tr>";
    cout << "</table>";
  } ///< if the savings-plan has to be shown
  hh.footer("implementation","implementation");
}

/**
 * implementation
 *
 * provides the implementation (concrete investment solutions)
 */
void investor_ui::implementation()
{
  int solve_result;
//  load_from_db(to_string(investor_id));
  
  investment_problem oInvestmentProbl(this->investor_id);
  try 
  {
    solve_result = oInvestmentProbl.solve();
  }
  catch (int e)
  {
   #ifdef DEBUG
    cout << "# error in investment_problem.solve(): " << __FILE__ << "(" << __FUNCTION__
                  << ") on line " << to_string(__LINE__) << "<br># ERR: " << e;
   #endif
  } 
  
  if (solve_result == 1)
  {
    show_implementation(&oInvestmentProbl);
  }
  else if (solve_result == 2) 
  {
    goal_list();
  }
  else if (solve_result == 3)
  {
    asset_list();
  }
  else
  {
    goal_list();
  }
}


/**
 * parse_simulation_waring
 * 
 * explain what a simulation actually is
 */
inline void investor_ui::parse_simulation_waring()
{
    cout << "<div class=\"alert alert-warning\" role=\"alert\"><strong>" << capitalize(t_warning2) << "!</strong> " << t_iui_simul_note << "</div>";
}

/**
 * simulation
 *
 */
void investor_ui::show_simulation()
{
  int g;
//  load_from_db(to_string(investor_id));  //load the investor object
  hh.header(investor_id, true, true);  // false as second param should not add javascript to hide/show the plans
    
  hh.show_toolBar("simulation",get_full_name());
  hh.aside(t_aside["simulation"]);
  
  //int i; cout << "<BR>before init"; for (i=1; i <= 20; i++) cout << " -- " << i;

  simulation oSimulation(this->investor_id);
  //cout << "<BR>before simulate"; for (i=1; i <= 20; i++) cout << " -- " << i;

  oSimulation.simulate();  ///< prepare a series of random returns for each asset class and history for each goal (ie. set goalZ[g].simulation_string)
  
  //cout << "<BR>after simulate"; for (i=1; i <= 20; i++) cout << " -- " << i;

  parse_simulation_waring();
  cout << "<br>";
  cout << "<p>" << t_iui_sim1 << oSimulation.get_nbr_goals() << t_iui_sim2 <<"</p>";
  cout << "<br>" << endl;

  /// show a field for the user to change the simulation horizon
  parse_simulation_duration_form(oSimulation.get_nbrMonths2simulate());
  
  /// -- report the market evolution
  parse_simulation_insight(&oSimulation);
 
  /// now show the feedback for each goal
//solve is included in simulate() {above}//  oSimulation.solve();

  for (g = 1; g <= oSimulation.get_nbr_goals(); g++)
    {
      parse_goal_box(&oSimulation, g, oSimulation.goalZ[g].simulation_string, t_iui_simulated);
/*
      //goalZ[g].load();  /// TODO: load goals in stead of recalcualting !!!!!!!!!!!!!!!!!!!!!!!!
     cout << "<div class=\"alert alert-info\">";
      cout << "<div class=\"";
      hh.cout_box_color(oSimulation.goalZ[g].color);
      cout << "\">";
      cout << "<h4>" << g << ". " << oSimulation.goalZ[g].description << "</h4> ";
      cout << "</div>";
      cout << "<ul>";
      // -- description
      cout << "<li><b>description</b>:" << oSimulation.goalZ[g] << "</li>";      
       // -- benchmark
      cout << "<li><b>benchmark</b>:<br>";
      plot_asset_composition(oSimulation.goalZ[g].benchmark, g);
      cout <<"</li>";
      
      	// -- savings plan
	cout << "<li><b>savings plan</b>:";
	parse_savings_plan(&oSimulation, g);

      
      //-- graph
      oSimulation.javaGraph(g, oSimulation.goalZ[g].simulation_string, "simulated evolution");
      cout << "<li><b>plot of the simulation</b>:</li>";
//      cout << "<div id=\"chartOverview"<<g<<"\" style=\"height:350px; width:650px;\"></div>";
      cout << "</ul>";
      cout << "</div>"; // alert alert-info
      */
    }
  cout << "<br>";
  parse_simulation_waring();
  hh.footer("simulation","simulation");
}

/**
 * follow_up
 *
 * shows a demo-follow up screen
 *
 *  - eventually with a scenario that the user can fill out: TODO
 */
void investor_ui::show_follow_up()
{
//  struct tm theDate;
  int g, simulation_length_mnths; 
  string mnth_max, the_comment, box_title, box_code;
//  load_from_db(to_string(investor_id));  //load the investor object
  hh.header(investor_id, false, true);  // false as second param should not add javascript to hide/show the plans
                                        // second param
  hh.show_toolBar("followup",get_full_name());
  hh.aside(t_aside["follow_up"]);

  follow_up oFollowUp(this->investor_id);

  oFollowUp.simulate();
  parse_simulation_waring();
  cout << "<br>";
  cout << "<p>" + t_iui_followup1 << oFollowUp.get_nbr_goals() << t_iui_followup2 +"<p>";

  /// show a field for the user to change the simulation horizon
  parse_simulation_duration_form(oFollowUp.get_nbrMonths2simulate(), "fu");
  
  /// show the market evolution
  parse_simulation_insight(&oFollowUp);
  
  /// show the dahsboard
//  cout << "<BR> oFollowUp.get_nbrMonths2simulate() = " << oFollowUp.get_nbrMonths2simulate();
  for (g = 1; g <= oFollowUp.get_nbr_goals(); g++) oFollowUp.prepare_javaVars_colors(g, oFollowUp.get_nbrMonths2simulate());
  oFollowUp.parse_dashboard();


  cout << "<h2>" << t_iui_followupgoals << "</h2>";
  /// show detailed feedback per goal
  for (g = 1; g <= oFollowUp.get_nbr_goals(); g++)
    {
      box_code  = "goalBox";
      box_title = "<h4>" + to_string(g) + ". " + oFollowUp.goalZ[g].description + "&nbsp;<span class=\"glyphicon glyphicon-triangle-bottom\"></span></h4>";
      cout << "<div class=\"" + hh.get_box_color_class(oFollowUp.goalZ[g].color) + "\">";
      cout << hh.collapse_open(box_code, box_title, g, false, true, hh.get_box_color_class(oFollowUp.goalZ[g].color));
      cout << "<ul>";
      // -- description
      cout << "<li><b>" << capitalize(t_description) << "</b>:" << oFollowUp.goalZ[g] << "</li>";
  /*    // -- benchmark
      cout << "<li><b>Benchmark</b>:<br>";
      plot_asset_composition(oFollowUp.goalZ[g].benchmark, g);
      cout <<"</li>";
      
      cout << "<li><b>Savings Plan</b>:<br>";
      parse_savings_plan(&oFollowUp, g);
      cout <<"</li>";
  */    
      // -- simulation plot
      cout << "<li><b>" << t_iui_maylook << mnth_max <<":</b>";
      //oFollowUp.javaGraph(g, oFollowUp.goalZ[g].simulation_string, "simulated evolution", oFollowUp.get_nbrMonths2simulate()); // this sets also the followup color
      oFollowUp.parse_javaGraph( g, oFollowUp.goalZ[g].simulation_string, t_plotlabels_evol[5]);
      simulation_length_mnths = min(oFollowUp.get_nbrMonths2simulate(),((goal_type_i2s[oFollowUp.goalZ[g].goal_type] == "rainy day savings") ? months2simulate() : oFollowUp.goalZ[g].realization_monthNbr));
      simulation_length_mnths = min(oFollowUp.get_nbrMonths2simulate(), oFollowUp.goalZ[g].realization_monthNbr);
      mnth_max = months2yms(simulation_length_mnths);
      the_comment = (simulation_length_mnths < oFollowUp.goalZ[g].realization_monthNbr) ? t_feedback[oFollowUp.goalZ[g].color] : t_feedback_post[oFollowUp.goalZ[g].color_followup] ;
      if (goal_type_i2s[oFollowUp.goalZ[g].goal_type] == "rainy day savings") the_comment = t_iui_rainyday;  
      
      cout << "</li>";
      cout << "<li><span class=\"" << hh.get_box_color_class(oFollowUp.goalZ[g].color_followup) << "\">" << t_iui_newcolor << " <b>" << oFollowUp.goalZ[g].color_followup << "</b>. " << t_iui_after << " " << mnth_max << t_iui_newadvice << ": <b><i>"<< the_comment <<"</i></b></span></li>";
      cout << "</ul>";
     cout << hh.collapse_close(box_code, g, true);
     cout << "</div>";
    }
  parse_simulation_waring();
  cout << "<br>";
  hh.footer("followup","follow_up");
}


/**
 * pie_plot
 *
 * displays a pie-chart for percentages
 */
void investor_ui::pie_plot(std::map<int, float> data, std::map <int, string> labels, string ref_code, string title, string colors)
{
  unsigned i;
  float the_total = 0;
  
  //normalize the data:
  for (i = 1; i <= data.size(); i++) the_total += data[i];
  for (i = 1; i <= data.size(); i++) data[i] = data[i] / the_total;

  cout << "\n<script class=\"code\" type=\"text/javascript\">$(document).ready(function(){var data = [";
  for(i=1; i <= data.size(); i++)
    {
    cout << "['" << labels[i] << " : " <<  round(data[i]*10000)/100 << "%'," << round(data[i]*10000)/100 << "]";
    if (i < data.size()) cout << ", ";
    }
  cout << "];";
  cout << "var plot"<<ref_code<<" = jQuery.jqplot ('"<<ref_code<<"', [data], ";
  cout << "{";
  cout << "title:\"" << title << "\",";
  cout << "seriesColors :" << colors << ", ";
  cout << "seriesDefaults: {";
        // Make this a pie chart.
  cout << "renderer: jQuery.jqplot.PieRenderer,";
  cout << "rendererOptions: {";
      // Put data labels on the pie slices.
      // By default, labels show the percentage of the slice.
  cout << "showDataLabels: true }},";
  cout << "legend: { show:true, location: 'e', showLabels:true}";
  cout << "}";
  cout << ");});</script>";
  //        cout << "<span id=\"floatLeft\" style=\"width:40%;\">";
  cout << "<div id=\""<<ref_code<<"\" style=\"height:" << to_string(data.size() * 34) << "px; width:600px; tr height:1em;\"></div>";
}

/**
 * plot_asset_composition
 *
 * displays a plot of the benchmark for a portfolio composition (benchmark)
 * benchmark = the portfolio composition in terms of assetclasses
 * ref_code  = a number to identify the plot (each plot needs a unique code)
 */
void investor_ui::plot_asset_composition(std::map<int, float> benchmark, int ref_code)
{
  pie_plot(benchmark, oAssetClass.get_assetList(), "assetComp" + to_string(ref_code), t_iui_bm_title, hh.assetClassColors);
}



/**
 * show_goal_help shows the screen that helps to create common goals
 */
void investor_ui::show_goal_help_form_body()
{  
  cout << "<h2>" << t_iui_g_title << "</h2>";
  cout << "<div class=\"alert alert-warning\" role=\"alert\">" << t_iui_g_warning << "</div>";
  cout << "<h3>" << t_iui_g_goals << ".</h3>";
  cout << "\n<form method=\"post\" action=\"" + oConfig.soft_url + "?a=ghs\" class=\"helpForm\">\n";
  cout << "<div class=\"goalHelpDiv\">";

  /// Retirement
  cout << hh.collapse_open("goalHelpDiv", t_iui_g_ret_title, 1, true, true);
  //cout << "<div class=\"alert alert-info\">";
 // cout << "<h3>Retirement</h3>\n";
  cout << t_iui_g_ret_desc;
  cout << "<fieldset>\n";
  cout << "<ol>\n";
  cout << "<li>\n";
  cout << "<label for=\"R_income\">" << t_iui_g_ret_income << "</label><input type=\"number\" name=\"R_income\" autofocus=\"false\" placeholder=\"1000\" value=\"\">\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"R_from_age\">" << t_iui_g_ret_agefrom << "</label><input type=\"number\" name=\"R_from_age\" autofocus=\"true\" placeholder=\"65\" value=\"\">" << t_iui_g_ret_agefromX << "\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"R_till_age\">" << t_iui_g_ret_agetill << "</label><input type=\"number\" name=\"R_till_age\" autofocus=\"false\" placeholder=\"\" value=\"90\">" << t_iui_g_ret_agetillX << "\n";
  cout << "</li>";
  cout << "</ol>\n";
  cout << "</fieldset>";
  //cout << "</div>\n";
  cout << hh.collapse_close("goalHelpDiv",1);

  /// Rainy Day Savings
  cout << hh.collapse_open("goalHelpDiv", t_iui_g_rainyd_title, 2, true, false);
  cout << t_iui_g_rainyd_desc;
  cout << "<fieldset>\n";
  cout << "<ol>\n";
  cout << "<li>\n";  
  //error_message     = "";

  cout << "<label for=\"RDS_amount\">" << t_iui_g_rainyd_amount << "</label><input type=\"number\" name=\"RDS_amount\" autofocus=\"true\" placeholder=\"5000\" value=\"\">\n";
  cout << "</li>\n";
  cout << "</ol>\n";
  cout << "</fieldset>";
  cout << hh.collapse_close("goalHelpDiv", 2, true);

 /// Insurances
  cout << hh.collapse_open("goalHelpDiv", t_iui_g_ins_title, 3, true, false);
  cout << t_iui_g_ins_desc;
  cout << hh.collapse_close("goalHelpDiv",3);

  /// Savings for (grand-) childeren
  cout << hh.collapse_open("goalHelpDiv", t_iui_g_child_title, 4, true, false);
  cout << t_iui_g_child_desc;
  cout << "<fieldset>\n";
  cout << "<ul>\n";
  cout <<   "<li><b>" << t_iui_g_child1_title << "</b>\n";
  cout <<     "<ol>\n";
  cout <<     "<li><label for=\"K1_desc\">"   << t_iui_g_child_name   << "</label><input type=\"text\" name=\"K1_desc\" placeholder=\"Amelia\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"K1_amount\">" << t_iui_g_amount << "</label><input type=\"number\" name=\"K1_amount\" placeholder=\"10000\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"K1_years\">"  << t_iui_g_due_in << "</label><input type=\"number\" name=\"K1_years\" placeholder=\"15\" value=\"\">&nbsp;" << t_years << "</li>\n";
  cout <<     "</ol></li>\n";
  cout <<   "<li><b>" << t_iui_g_child1_title << "</b>\n";
  cout <<     "<ol>\n";
  cout <<     "<li><label for=\"K2_desc\">"   << t_iui_g_child_name   << "</label><input type=\"text\" name=\"K2_desc\" placeholder=\"Amelia\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"K2_amount\">" << t_iui_g_amount << "</label><input type=\"number\" name=\"K2_amount\" placeholder=\"10000\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"K2_years\">"  << t_iui_g_due_in << "</label><input type=\"number\" name=\"K2_years\" placeholder=\"15\" value=\"\">&nbsp;" << t_years << "</li>\n";
  cout <<     "</ol></li>\n";
  cout <<   "<li><b>" << t_iui_g_child1_title << "</b>\n";
  cout <<     "<ol>\n";
  cout <<     "<li><label for=\"K3_desc\">"   << t_iui_g_child_name   << "</label><input type=\"text\" name=\"K3_desc\" placeholder=\"Amelia\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"K3_amount\">" << t_iui_g_amount << "</label><input type=\"number\" name=\"K3_amount\" placeholder=\"10000\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"K3_years\">"  << t_iui_g_due_in << "</label><input type=\"number\" name=\"K3_years\" placeholder=\"15\" value=\"\">&nbsp;" << t_years << "</li>\n";
  cout <<     "</ol></li>\n";
  cout << "</ul>\n";
  cout << "</fieldset>";
  cout << hh.collapse_close("goalHelpDiv",4);


  /// Foreseeable expenses
  cout << hh.collapse_open("goalHelpDiv", t_iui_g_fex_title, 5, true, false);
  cout << t_iui_g_fex_desc;
  cout << "<fieldset>\n";
  cout << "<ul>\n";
  cout <<   "<li><b>First Expense</b>\n";
  cout <<     "<ol>\n";
  cout <<     "<li><label for=\"FE1_desc\">" << t_iui_g_descr << "</label><input type=\"text\" name=\"FE1_desc\" placeholder=\"Repair House\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"FE1_amount\">" << t_iui_g_amount << "</label><input type=\"number\" name=\"FE1_amount\" placeholder=\"10000\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"FE1_years\">" << t_iui_g_due_in << "</label><input type=\"number\" name=\"FE1_years\" placeholder=\"15\" value=\"\">&nbsp;" << t_years << "</li>\n";
  cout <<     "</ol></li>\n";
  cout <<   "<li><b>Second Expense</b>\n";
  cout <<     "<ol>\n";
  cout <<     "<li><label for=\"FE2_desc\">" << t_iui_g_descr << "</label><input type=\"text\" name=\"FE2_desc\" placeholder=\"New Car\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"FE2_amount\">" << t_iui_g_amount << "</label><input type=\"number\" name=\"FE2_amount\" placeholder=\"10000\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"FE2_years\">" << t_iui_g_due_in << "</label><input type=\"number\" name=\"FE2_years\" placeholder=\"15\" value=\"\">&nbsp;" << t_years << "</li>\n";
  cout <<     "</ol></li>\n";
  cout <<   "<li><b>Third Expense</b>\n";
  cout <<     "<ol>\n";
  cout <<     "<li><label for=\"FE3_desc\">" << t_iui_g_descr << "</label><input type=\"text\" name=\"FE3_desc\" placeholder=\"Maintainance Yacht\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"FE3_amount\">" << t_iui_g_amount << "</label><input type=\"number\" name=\"FE3_amount\" placeholder=\"10000\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"FE3_years\">" << t_iui_g_due_in << "</label><input type=\"number\" name=\"FE3_years\" placeholder=\"15\" value=\"\">&nbsp;" << t_years << "</li>\n";
  cout <<     "</ol></li>\n";
  cout << "</ul>\n";
  cout << "</fieldset>";
  cout << hh.collapse_close("goalHelpDiv",5);

  /// Life Dream
  cout << hh.collapse_open("goalHelpDiv", "Life dreams", 6, true, false);
  cout << "<p>Your personal life dream: art purchase, travel, yacht, a gift to a good cause, etc.</p>";
  cout << "<fieldset>\n";
  cout << "<ul>\n";
  cout <<   "<li><b>First Life Dream</b>\n";
  cout <<     "<ol>\n";
  cout <<     "<li><label for=\"LD1_desc\">" << t_iui_g_descr << "</label><input type=\"text\" name=\"LD1_desc\" placeholder=\"Yacht\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"LD1_amount\">" << t_iui_g_amount << "</label><input type=\"number\" name=\"LD1_amount\" placeholder=\"100000\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"LD1_age\">" << t_iui_g_fex_age<< "</label><input type=\"number\" name=\"LD1_age\" placeholder=\"55\" value=\"\">&nbsp;" << t_yearsold << "</li>\n";
  cout <<     "</ol></li>\n";
  cout <<   "<li><b>Second Life Dream</b>\n";
  cout <<     "<ol>\n";
  cout <<     "<li><label for=\"LD2_desc\">" << t_iui_g_descr << "</label><input type=\"text\" name=\"LD2_desc\" placeholder=\"World Travel\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"LD2_amount\">" << t_iui_g_amount << "</label><input type=\"number\" name=\"LD2_amount\" placeholder=\"100000\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"LD2_age\">" << t_iui_g_fex_age<< "</label><input type=\"number\" name=\"LD2_age\" placeholder=\"65\" value=\"\">" << t_yearsold << "</li>\n";
  cout <<     "</ol></li>\n";
  cout <<   "<li><b>Third Life Dream</b>\n";
  cout <<     "<ol>\n";
  cout <<     "<li><label for=\"LD3_desc\">" << t_iui_g_descr << "</label><input type=\"text\" name=\"LD3_desc\" placeholder=\"Gift to Good Cause\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"LD3_amount\">" << t_iui_g_amount << "</label><input type=\"number\" name=\"LD3_amount\" placeholder=\"100000\" value=\"\"></li>\n";
  cout <<     "<li><label for=\"LD3_age\">" << t_iui_g_fex_age<< "</label><input type=\"number\" name=\"LD3_age\" placeholder=\"75\" value=\"\">" << t_yearsold << "</li>\n";
  cout <<     "</ol></li>\n";
  cout << "</ul>\n";
  cout << "</fieldset>";
  cout << hh.collapse_close("goalHelpDiv",6);

  cout << "<button class=\"btn btn-primary\" type=\"submit\" value=\"Submit\">" << t_iui_g_add << "</button>\n&nbsp;";
  cout << "<button class=\"btn btn-primary\" type=\"reset\" value=\"reset\">"<< t_clear_form <<"</button>\n&nbsp;";
  cout << "<button class=\"btn btn-primary\" onclick=\"window.location.href='/" << oConfig.soft_url << "a=gl'\">" << t_cancel << "</button>";
  cout << "<input type=\"hidden\" name=\"a\" value=\"ghs\" />&nbsp;\n";
  cout << "</form>\n";

  cout << "</div>"; // goalHelpDiv
}

/**
 * goal_help
 */
void investor_ui::goal_help_form()
{
  hh.header(investor_id);
  show_goal_help_form_body();
  hh.footer("","");
}


/**
 * goal_help_save saves the account information
 *
 */
void investor_ui::goal_help_save()
{
  aGOAL the_goal(investor_id);
  int k;

  ///--- Retirement
  string R_from_age   = cgi("R_from_age");
  string R_till_age   = cgi("R_till_age");
  string R_income     = cgi("R_income");
  if((R_from_age != "") && (R_till_age != "") && (R_income != ""))
  {
    float from_age = atof(R_from_age.c_str());
    float till_age = atof(R_till_age.c_str());
    if (from_age <= age()) 
    {
      from_age = this->age(0);
      std_message = std_message + "<li>" + t_iui_g_save_er + "</li>";
    }
    if (from_age < till_age)
    {
      string f_dateStr = mNbr2dateStr(age2monthNbr(from_age));
      string t_dateStr = mNbr2dateStr(age2monthNbr(till_age));
#ifdef DEBUG
      debug_info = debug_info + "<br>f_dateStr = " + f_dateStr + ", mNbr = " + to_string(age2monthNbr(from_age))+ ", age = " + to_string(from_age);
      debug_info = debug_info + "<br>t_dateStr = " + t_dateStr + ", mNbr = " + to_string(age2monthNbr(till_age))+ ", age = " + to_string(till_age);
#endif
      if (the_goal.set_amount(R_income) && the_goal.set_from_date(f_dateStr) && the_goal.set_till_date(t_dateStr))
      {
        the_goal.set_goal_type(to_string(goal_type_s2i["income from/to"]));
        the_goal.set_description("Extra income during retirement");
        the_goal.set_currency(this->currency);
        the_goal.set_priority("1");
        the_goal.set_frequency("M"); 
        the_goal.set_realization_age(dateStr2Age(t_dateStr), this->age(0));
        the_goal.set_max_shortfall("0");
        the_goal.add_to_db();
      }
    }
    else
    {
      error_message = error_message + "<li>Sorry, I failed to add the RETIREMENT goal (note that the from-date must be in the future but before the end date; provided: from_age=" + R_from_age + ", till_age=" + R_till_age + ")), please retry!</li>";
    }
  }

  ///--- Rainy Day
  string RDS_amount   = cgi("RDS_amount");
  //the_goal = new aGOAL;  //xxxxxxxxxxxxxx
  if(RDS_amount != "")
  {
    if (atof(RDS_amount.c_str()) > 0)
    {
      string end_dateStr = mNbr2dateStr(age2monthNbr(simulate_till_age));
      the_goal.set_amount(RDS_amount);
      the_goal.set_from_date(tm2DateStr(get_tm(0)));
      the_goal.set_till_date(end_dateStr);
      the_goal.set_goal_type(to_string(goal_type_s2i["rainy day savings"]));
      the_goal.set_description("Rainy day savings");
      the_goal.set_currency(this->currency);
      the_goal.set_priority("3");
      the_goal.set_frequency("O");
      the_goal.set_realization_age(to_string(simulate_till_age), this->age(0));
      the_goal.set_max_shortfall("0");
      the_goal.add_to_db();
    }
    else
    {
      error_message = error_message + "<li>Sorry, the RAINY DAY savings should be a positive amount.</li>";
    }
  }

  string g_desc;
  string g_amount;
  string g_years ;
  string g_age;

  float g_age_fl;


  ///-- Kids
  for (k = 1; k <=3; k++)
  {
      g_desc   = cgi("K" + to_string(k) + "_desc");
      g_amount = cgi("K" + to_string(k) + "_amount");
      g_years  = cgi("K" + to_string(k) + "_years");

      if (g_desc + g_amount + g_years != "")
      {
      if (atof(g_years.c_str()) > 0)
      {
        the_goal.set_amount(g_amount);
        g_age_fl = this->age(0) + atof(g_years.c_str());
        the_goal.set_realization_age(to_string(g_age_fl), this->age(0));
        the_goal.set_from_date(mNbr2dateStr(age2monthNbr(g_age_fl)));
        the_goal.set_till_date(the_goal.from_date);
        the_goal.set_goal_type(to_string(goal_type_s2i["amount@date"]));
        the_goal.set_description(g_desc);
        the_goal.set_currency(this->currency);
        the_goal.set_priority("5");
        the_goal.set_frequency("O");
        the_goal.set_max_shortfall("0");
        the_goal.add_to_db();
      }
      else
      {
      error_message = error_message + "<li>The spending for your kids has to be in the FUTURE.</li>";
      }
    }
  }

  ///Foreseeable expenses
  for (k = 1; k <=3; k++)
  {
      g_desc   = cgi("FE" + to_string(k) + "_desc");
      g_amount = cgi("FE" + to_string(k) + "_amount");
      g_years  = cgi("FE" + to_string(k) + "_years");
      if (g_desc + g_amount + g_years != "")
      {

      if (atof(g_years.c_str()) > 0)
      {
        the_goal.set_amount(g_amount);
        g_age_fl = this->age(0) + atof(g_years.c_str());
        the_goal.set_realization_age(to_string(g_age_fl), this->age(0));
        the_goal.set_from_date(mNbr2dateStr(age2monthNbr(g_age_fl)));
        the_goal.set_till_date(the_goal.from_date);
        the_goal.set_goal_type(to_string(goal_type_s2i["amount@date"]));
        the_goal.set_description(g_desc);
        the_goal.set_currency(this->currency);
        the_goal.set_priority("7");
        the_goal.set_frequency("O");
        the_goal.set_max_shortfall("0");
        the_goal.add_to_db();
      }
      else
      {
      error_message = error_message + "<li>The foreseeable spendings have to be in the FUTURE.</li>";
      }
    }
  }

  ///Life Dreams
  for (k = 1; k <=3; k++)
  {
      g_desc   = cgi("LD" + to_string(k) + "_desc");
      g_amount = cgi("LD" + to_string(k) + "_amount");
      g_age    = cgi("LD" + to_string(k) + "_age");

      if (g_desc + g_amount + g_age != "")
      {

      g_age_fl = atof(g_age.c_str());
      if (g_age_fl > age(0))
      {
        the_goal.set_amount(g_amount);
        the_goal.set_realization_age(g_age, this->age(0));
        the_goal.set_from_date(mNbr2dateStr(age2monthNbr(g_age_fl)));
        the_goal.set_till_date(the_goal.from_date);
        the_goal.set_goal_type(to_string(goal_type_s2i["amount@date"]));
        the_goal.set_description(g_desc);
        the_goal.set_currency(this->currency);
        the_goal.set_priority("9");
        the_goal.set_frequency("O");
        the_goal.set_max_shortfall("0");
        the_goal.add_to_db();
      }
      else
      {
      error_message = error_message + "<li>The spending for your kids has to be in the FUTURE.</li>";
      }
    }
  }

  if (error_message == "")
  {
    hh.header(investor_id);
    hh.show_toolBar("goals",get_full_name());
    oGoal.list(investor_id, true);        // show the t_before_list and list existing and show input form for new
    hh.aside(t_aside["goalInfo"]);
    hh.footer("goals","goal");
  }
  else
  {
    hh.header(0);
    hh.show_toolBar("register");
    show_goal_help_form_body();
    hh.aside(t_aside["goalHelpFail"]);
    hh.footer("goals","goal");
  }

}  // goal_help_save

/**
 * parse_savings_plan
 * 
 * prints the savings plan to the screen
 */
void investor_ui::parse_savings_plan(investment_problem* oInvProbl, int g)
{
  struct tm theDate = get_tm(0);
  int i;
  cout << endl;
  cout << "<button id=\"btnShowSP" << g << "\">" << t_show << "</button>";
  cout << "<button id=\"btnHideSP" << g << "\">" << t_hide << "</button>";
  cout << "<div id=\"savingsPlan" <<  g << "\">";
  cout << endl;
  cout << "<table border=\"1\" class=\"savingPlan\">";
  //cout << "<tr><th>Date</th><th>Amount</th><th>Currency</th></tr>" << endl;
  cout << "<tr><th>" << capitalize(t_date) << "</th><th>" << capitalize(t_amount) << "</th></tr>" << endl;
  for (i=0; i<= oInvProbl->goalZ[g].realization_monthNbr;i++)
  {
    if (oInvProbl->goalZ[g].saving_plan[i] > 0)
    { // only show an entry in the table if there are savings
      cout << "<tr>";
      cout << "<td>" << tm2DateStr(theDate) << "</td>";
      //cout << "<td>" << to_string(std::printf("%.2f",oInvProbl->goalZ[g].saving_plan[i])) << "</td>";
      cout << "<td>" << curr_format(oInvProbl->goalZ[g].saving_plan[i], oInvProbl->goalZ[g].currency) << "</td>";
      //cout << "<td>" << oInvProbl->goalZ[g].currency << "</td>";
      cout << "</tr>" << endl;
    }
    if (theDate.tm_mon <= 10) theDate.tm_mon++;
      else
        {
        theDate.tm_year++;
        theDate.tm_mon = 0;
        }
  }
  cout << "</table></div>";
  cout << "<button id=\"btnHide2SP" << g << "\">" << t_iui_hidesavings << "</button>";  // second hide button under the list
}

/**
 * plot_total_portfolio_ac
 * 
 * plots a pie-chart of the asset composition ofthe total portfolio for a given month-number
 */
void investor_ui::plot_total_portfolio_ac(investment_problem * oInvProbl,int horizon_mnths)
{
  int g, m;
  unsigned ac;
  float savings_for_goal;
  std::map<int, float> portfolio_composition;

  for(ac=1; ac <= NBR_ASSET_CLASSES; ac++) portfolio_composition[ac] = 0;
  for (g = 1; g <= oInvProbl->get_nbr_goals(); g++)
  {
    savings_for_goal = 0;
    for (m = 0; m <= min(horizon_mnths, oInvProbl->goalZ[g].realization_monthNbr); m++) 
    {
      savings_for_goal += (oInvProbl->goalZ[g].saving_plan[m]);
    }
    for (ac=1; ac <= NBR_ASSET_CLASSES; ac++)
    {
      portfolio_composition[ac] += oInvProbl->goalZ[g].benchmark[ac] * savings_for_goal;
      //cout << "portfolio_composition[" << ac << "] = " << portfolio_composition[ac];
    }
  }
//  plot_asset_composition(portfolio_composition, 1000 + horizon_mnths);  // add 1000 to avoid re-using an existing number (assuming the user uses less than 1000 goals
  pie_plot(portfolio_composition, oAssetClass.get_assetList(), "assetCompTotal" + to_string(horizon_mnths), t_iui_bm_title, hh.assetClassColors);
}


/**
 * show_total_portfolio
 * 
 * shows the benchmark of the the portfolio in month 6
 * 
 */

void investor_ui::show_total_portfolio(investment_problem * oInvProbl)
{
  unsigned mNbr;
  
  cout << "<div class=\"alert alert-info\">\n";
  cout << "<h2>" << t_iui_totportf << "</h2>\n";
  cout << t_iui_totportf_desc;
  cout << "<p>Below we show your average composition on " + to_string(oConfig.total_portf_monthNbrs.size()) + " different horizons so that you can choose to hold a portfolio equal to the average or make it evolve.</p>\n";
  cout << "<ul>";
  for (mNbr = 1; mNbr <= oConfig.total_portf_monthNbrs.size(); mNbr++)
  {
    cout << "<li>On a horizon of " << to_string(oConfig.total_portf_monthNbrs[mNbr-1]) << " months your portfolio should look approximately as follows:<br>";
    plot_total_portfolio_ac(oInvProbl, oConfig.total_portf_monthNbrs[mNbr-1]);
    cout << "</li>\n";
  }
  cout << "</ul>";
  cout << "</div>\n";
}


/**
 * parse_simulation_duration_form
 */
void investor_ui::parse_simulation_duration_form(int nbrMonths, string action)
{
  int nYrs   = (int)floor(nbrMonths / 12);
  int nMnths = nbrMonths - nYrs * 12;
  cout << "<div class=\"alert alert-info\">";
  cout << "\n<form method=\"post\" action=\"" + oConfig.soft_url + "\" id=\"simulation_duration\">\n";
  cout << "<fieldset>\n";
  cout << "<h2>" << t_simulation_duration << "</h2>";
  cout << "<ol>\n";
  cout << "<li>\n";
  cout << "<label for=\"nYears\" id=\"follow_up_nbrYrs\" align=\"left\">years</label>"
       << "<input type=\"number\" name=\"nYears\" autofocus=\"true\" required min=\"0\" max=\"" << (int)(MAX_MNTHS_2_SIMULATE / 12) << "\"  placeholder=\"1\" value=\""        << nYrs << "\">\n";
  cout << "</li>\n<li>";
  cout << "<label for=\"nMonths\" id=\"follow_up_nbrMonths\" >months</label><input type=\"number\" name=\"nMonths\" autofocus=\"false\" required min=\"0\" max=\"" << MAX_MNTHS_2_SIMULATE << "\" placeholder=\"0\" value=\"" << nMnths << "\">\n";
  cout << "</li>\n<li>";
  cout << "<button class=\"btn btn-primary\" type=\"submit\" value=\"Submit\" id=\"sim_dur\">Simulate Again</button>\n&nbsp;";
//  cout << "<button type=\"reset\" value=\"reset\">Reset</button>\n&nbsp;";
  cout << "</li></ol>\n";
cout << "</fieldset>";
  cout << "<input type=\"hidden\" name=\"a\" value=\"" << action << "\" />&nbsp;\n";
  cout << "</form>\n";
  cout << "</div>";
}

/**
 * parse_simulation_insight
 */
void investor_ui::parse_simulation_insight(simulation *oSim)
{
  cout << "<div class=\"alert alert-info\">";
  cout << "<H2>How this simulation over " << months2yms(oSim->get_nbrMonths2simulate()) << " worked out</H2>";
  oSim->plot_market_evol();
  cout << "<div id=\"chartMEvol\" style=\"height:350px; width:650px;\"></div>";
  cout << "<p>To see another simulation: " << "<button class=\"btn btn-primary\" type=\"submit\" value=\"Submit\" id=\"sim_dur\">Simulate Again</button>\n&nbsp;</p>";
  cout << "</div>";
}
