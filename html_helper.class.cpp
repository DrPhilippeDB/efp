class html_helper
{
public:
  html_helper();
  void footer(string tab_name, string extraInfo ="");
  void show_home();
  void header(int iid=0, bool addSavingsPlan = false, bool addPlots = false);
  string get_string(const std::string& varName);
  const string c_salt = "k35f9vfgDtjTe1";
  void show_toolBar(string tab_name, string usrName = "");
  void next_step(int stepNbr, int subStepNbr);
//  string dropDown_currency();
  void aside(const string& textLine);
  void cout_box_color(string the_color);
  string get_box_color_class(string the_color);
  string get_glyphicon(string the_color);

//-- the colors used in the graphs: red,green black, etc.:
    const string seriesColorsGoalPlot ="[ 'rgba(160, 0, 0, 0.6)', 'rgba(0, 0, 160, 0.6)', 'rgba(0, 160, 0, 0.6)', \"#000\", \"#663\", \"#958c12\", \"#953579\", \"#4b5de4\", \"#d8b83f\", \"#ff5800\", \"#0085cc\"]";
//  const string seriesColorsGoalPlot ="[ \"#ff3333\", \"#33f\", \"#3a3\", \"#000\", \"#663\", \"#958c12\", \"#953579\", \"#4b5de4\", \"#d8b83f\", \"#ff5800\", \"#0085cc\"]";

  ///-- the asset-class-colors, optimized for 1 cash, 3 bonds, 3 equity and 3 others:
  const string assetClassColors ="['#999', '#0c3', '#396', '#0c9', '#3cf', '#69f', '#96f', '#f93', '#fc3', '#f63', '#33f']";

  ///-- the colors for the standard portfolios (investment funds)
  const string stdPortfColors   ="['#999', '#0c3', '#396', '#0c9', '#3cf', '#69f', '#96f', '#f93', '#fc3', '#f63', '#33f']";


  string terms_of_use();
  string privacy_policy();
  string cookie_policy();
  string collapse_open(string parent_id, string title, int nbr, bool add_triangle = true, bool is_open = true, string xtra_body_class = "");
  string collapse_close(string parent_id = "", int nbr = 0, bool add_triangle = true);
  

private:
  void header_menu_bar();
  void parse_date_time();
  void show_args(int argc, char **argv);
  void parse_breadcrumb(int tab, int sub_tab);
  void parse_title(int tab, int sub_tab);

  const string c_content_header  = "Content-type:text/html\r\n\r\n";
  const string c_doc_type        = "<!DOCTYPE html>";

  std::map<int, string> scale125i2s;  ///< a scale from 1 to 5, int to string
  typedef std::map<string, string> STRMAP;
  typedef std::map<int, STRMAP > STEPDEF;
  STEPDEF steps;
  std::map<int, STEPDEF>  sub_steps;
  int get_prev_step(int theStep, int theSubStep);
  int get_prev_sub_step(int theStep, int theSubStep);
  int get_next_step(int theStep, int theSubStep);
  int get_next_sub_step(int theStep, int theSubStep);
  bool sub_step_exists(int theStep, int theSubStep);
  std::map<string, int> step_nbrs;
  std::map<string, int> sub_step_nbrs;
  int get_step_nbr(string step_name);
  int get_sub_step_nbr(string sub_step_name);
  /*
  const string c_tab_names[NBR_TABS] = {"Home","Login", "Goals", "Inventory", "Feedback", "Simulation", "Follow Up"};
  const string c_tab_titles[NBR_TABS] = {
    "Welcome to " + oConfig.soft_name,    // home
    "",                             //login
    "State <strong>YOUR</strong> personal life goals as clear as possible",    //goals
    "Take your time to tell the software about your savings and future savings capacity",  //inventory
    "Taking into account Your goals and Your savings capacity, this seems a reasonable plan",  //feedback
    "Please see here what <strong>could</strong> happen: one of the millions of possible scenarios",  // simulation
    "Here you see one of the possible scenarios if you would not do anything between now and the given moment" //followup
    };
  const string c_sub_tab_titles[NBR_TABS][NBR_SUB_TABS] ={
    {"","",""},
    {"Please log in if you registered before","Register if you have no account yet",""},
    {"","",""},
    {"List here Your EXISTING savings","List here Your FUTURE savings capacity",""},
    {"","",""},
    {"","",""},
    {"","",""}
  };
  const string c_tab_urls[NBR_TABS]  = {
    oConfig.soft_url + "?a=h",
    oConfig.soft_url + "?a=rf",
    oConfig.soft_url + "?a=gl",
    oConfig.soft_url + "?a=if",
    oConfig.soft_url + "?a=f",
    oConfig.soft_url + "?a=s",
    oConfig.soft_url + "?a=fu"};
  const string c_sub_tab_names[NBR_TABS][NBR_SUB_TABS] = {
    {"","",""},
    {"Login","Register",""},
    {"","",""},
    {"Assets","Cash Flows",""},
    {"","",""},
    {"","",""},
    {"","",""}
  };
  const string c_sub_tab_urls[NBR_TABS][NBR_SUB_TABS]  = {
    {"","",""},
    {oConfig.soft_url + "?a=lf",oConfig.soft_url + "?a=rf",""},
    {"","",""},
    {oConfig.soft_url + "?a=if",oConfig.soft_url + "?a=cl",""},
    {"","",""},
    {"","",""},
    {"","",""}};
    
    */
  const string c_right_menu_names[NBR_RIGHT_MENU] = {
    t_leftmenu["account"], 
    t_leftmenu["config"],
    t_leftmenu["disclaimers"],
    t_leftmenu["logout"]
  };
  const string c_right_menu_urls[NBR_RIGHT_MENU]  = {
    oConfig.soft_url + "?a=ie",
    oConfig.soft_url + "?a=se",
    oConfig.soft_url + "?a=d",
    oConfig.soft_url + "?a=io"
  };
const string c_arrow = "&nbsp;<img src=\"" + oConfig.css_dir + "next.gif\" border=\"0\" width=\"5\" height=\"9\" alt=\"\" class=\"noPadding\">&nbsp;";
  void show_social();
  
  void navbar_start();
  void navbar_item(int k, string usr_name = "", string tab_name = "");
  void navbar_end();
  void navbar_box(int k, string usr_name = "");
  
};

/**
 * CONSTRUCTOR ==> initalizations
 * */
html_helper::html_helper()
{
///note that these definitions cannot be done at declaration (must be in a function!)
  
   /// HOME
   int step = 1, sub_step = 1;  
   steps[step]["name"]  = "Home";
   steps[step]["url"]   = oConfig.soft_url + "?a=h";
   steps[step]["title"] = t_titles["welcome"];
   steps[step]["must_login"] = "N";
   step_nbrs["home"]        = step;    sub_step_nbrs["home"]        = 0;
   
   /// login & registert
 /*  step++;
   sub_step = 1;
   step_nbrs["login"]       = step;    sub_step_nbrs["login"]       = sub_step;
   steps[step]["name"]  = "Identification";
   steps[step]["url"]   = oConfig.soft_url + "?a=rf";
   steps[step]["title"] = "";
     sub_steps[step][sub_step]["name"] = "Login";
     sub_steps[step][sub_step]["url"] = oConfig.soft_url + "?a=lf";
     sub_steps[step][sub_step]["title"] = "";//"Log In";
     sub_step++;
     step_nbrs["register"]    = step;    sub_step_nbrs["register"]    = sub_step;
     sub_steps[step][sub_step]["name"] = "Register";
     sub_steps[step][sub_step]["url"] = oConfig.soft_url + "?a=rf";
     sub_steps[step][sub_step]["title"] = "";//"Register";
   steps[step]["must_login"] = "N";*/
   
   /// Personalize
   step++;
   step_nbrs["personalize"] = step;    sub_step_nbrs["personalize"] = 0;
   steps[step]["name"]  = "Personalize";
   steps[step]["url"]   = oConfig.soft_url + "?a=p";
   steps[step]["title"] = t_titles["personalize"];
   steps[step]["must_login"] = "Y";

   /// Goals
   step++;
   step_nbrs["goals"]       = step;    sub_step_nbrs["goals"]       = 0;
   steps[step]["name"]  = "Goals";
   steps[step]["url"]   = oConfig.soft_url + "?a=gl";
   steps[step]["title"] = t_titles["goal"];;
   steps[step]["must_login"] = "Y";

   /// Assets & cash flows
   step++;
   sub_step = 1;
   step_nbrs["inventory"]      = step;    sub_step_nbrs["inventory"]      = sub_step;
   steps[step]["name"]  = "Inventory";
   steps[step]["url"]   = oConfig.soft_url + "?a=al";
   steps[step]["title"] = t_titles["inventory"];
     sub_steps[step][sub_step]["name"] = "Actual Assets";
     sub_steps[step][sub_step]["url"] = oConfig.soft_url + "?a=al";
     sub_steps[step][sub_step]["title"] = t_titles["asset"];
     sub_step++;
     step_nbrs["cfs"]         = step;    sub_step_nbrs["cfs"]         = sub_step;
     sub_steps[step][sub_step]["name"] = "Future Savings and expenses";
     sub_steps[step][sub_step]["url"] = oConfig.soft_url + "?a=cl";
     sub_steps[step][sub_step]["title"] = t_titles["cash_flow"];
   steps[step]["must_login"] = "Y";

   /// feedback
   step++;
   step_nbrs["feedback"]    = step;    sub_step_nbrs["feedback"]    = 0;
   steps[step]["name"]  = "Feedback";
   steps[step]["url"]   = oConfig.soft_url + "?a=f";
   steps[step]["title"] = t_titles["feedback"];
   steps[step]["must_login"] = "Y";
   
   /// feedback
   step++;
   step_nbrs["implementation"]    = step;    sub_step_nbrs["implementation"]    = 0;
   steps[step]["name"]  = "Implementation";
   steps[step]["url"]   = oConfig.soft_url + "?a=b";
   steps[step]["title"] = t_titles["implementation"];
   steps[step]["must_login"] = "Y";
   
   /// Extra
   step++;
   sub_step = 1;
   step_nbrs["simulation"]      = step;    sub_step_nbrs["simulation"]      = sub_step;
   steps[step]["name"]  = "Extra";
   steps[step]["url"]   = oConfig.soft_url + "?a=s";
   steps[step]["title"] = t_titles["simulation"];
     sub_steps[step][sub_step]["name"] = "Simulation";
     sub_steps[step][sub_step]["url"] = oConfig.soft_url + "?a=s";
     sub_steps[step][sub_step]["title"] = t_titles["simulation"];
     sub_step++;
     step_nbrs["followup"]         = step;    sub_step_nbrs["followup"]    = sub_step;
     sub_steps[step][sub_step]["name"] = "Follow Up";
     sub_steps[step][sub_step]["url"] = oConfig.soft_url + "?a=fu";
     sub_steps[step][sub_step]["title"] = t_titles["follow_up"];
   steps[step]["must_login"] = "Y";
   
/*
   /// simulation
   step++;
   step_nbrs["simulation"]  = step;    sub_step_nbrs["simulation"]  = 0;
   steps[step]["name"]  = "Simulation";
   steps[step]["url"]   = oConfig.soft_url + "?a=s";
   steps[step]["title"] = t_titles["simulation"];
   steps[step]["must_login"] = "Y";

   /// followup
   step++;
   step_nbrs["followup"]    = step;    sub_step_nbrs["followup"]    = 0;
   steps[step]["name"]  = "Follow-Up";
   steps[step]["url"]   = oConfig.soft_url + "?a=fu";
   steps[step]["title"] = t_titles["follow_up"];
   steps[step]["must_login"] = "Y";
   */
}

/**
 * get_prev_step
 */
inline int html_helper::get_prev_step(int theStep, int theSubStep)
{
  if (theStep <= 1) return 0;
  if (theSubStep > 1) 
  {
    return theStep;
  }
  else
  {
    return theStep - 1;
  }
}
/**
 * get_next_step
 */
inline int html_helper::get_next_step(int theStep, int theSubStep)
{
  if (theStep <= 0) return 1; //erroneous input, so back to the safe home-screen
  if (theStep == 1) return 0; //at login, we do not show the next step (would not work)
  // if there is a next substep, then stay in this step
  auto outerIt = sub_steps.find(theStep);
  if (outerIt != sub_steps.end())
  {
    auto innerMapPtr = outerIt->second;
    const int KeyInner = theSubStep + 1;
    auto innerIt = innerMapPtr.find(KeyInner);
    if (innerIt != innerMapPtr.end()) return theStep;
  }
  if (steps.find(theStep+1) != steps.end()) return theStep + 1;  //if there is a next step, then return it
  return 0;
}

/**
 * get_next_sub_step
 */
inline int html_helper::get_next_sub_step(int theStep, int theSubStep)
{
  auto outerIt = sub_steps.find(theStep);  
  //if there are substeps 
  if (outerIt != sub_steps.end())
  {
    auto innerMapPtr = outerIt->second;
    const int KeyInner = theSubStep+1;
    auto innerIt = innerMapPtr.find(KeyInner);
    if (innerIt != innerMapPtr.end()) 
    {
      return theSubStep+1;
    }
  }
  //so, now there are no substeps or there is no next one, so
  outerIt = sub_steps.find(theStep + 1); // go look in the next step
  if (outerIt != sub_steps.end())
  {
    auto innerMapPtr = outerIt->second;
    const int KeyInner = 1;
    auto innerIt = innerMapPtr.find(KeyInner);
    if (innerIt != innerMapPtr.end()) 
    {
      return 1;
    }
  }
  return 0;
}
/**
 * get_prev_sub_step
 * 
 * xxxxxxxxxxxxxxxxxxxxxxxxxxxNOT OK!!!!!!!!!!!
 * TODO: repair this function, it does not work for the step after one with sub-steps
 */
inline int html_helper::get_prev_sub_step(int theStep, int theSubStep)
{
  if (theSubStep > 1) return theSubStep - 1;
  if (theStep <= 1)   return 0;
  // now we have to fing the highest substep of the previous step
  
  
  auto outerIt = sub_steps.find(theStep - 1);  
  if (outerIt != sub_steps.end())
  {
    auto innerMapPtr = outerIt->second;
    const int KeyInner = 1;
    auto innerIt = innerMapPtr.find(KeyInner);
    if (innerIt != innerMapPtr.end()) 
    {
      return KeyInner;
    }
  }
  return 0;
}

/**
 * sub_step_exists
 */
inline bool html_helper::sub_step_exists(int theStep, int theSubStep)
{
  auto outerIt = sub_steps.find(theStep);
  if (outerIt != sub_steps.end())
  {
    auto innerMapPtr = outerIt->second;
    const int KeyInner = theSubStep;
    auto innerIt = innerMapPtr.find(KeyInner);
    if (innerIt == innerMapPtr.end()) 
    {
      return false;
    }
    else
    {
      return true;
    }
  }
  else
  {
    return false;
  }
}

/**
 * get_step_nbr
 */
int html_helper::get_step_nbr(string step_name)
{
 if (step_name == "") return 0;
 try 
 {
   return step_nbrs.at(step_name);
 }
 catch (std::out_of_range& e)
 {
#ifdef DEBUG
   std::cerr << e.what() << std::endl;
#endif
   cout << "error no. HH001 : ";// << step_name;
 }
 return -1;
}

/**
 * get_sub_step_nbr
 */
int html_helper::get_sub_step_nbr(string sub_step_name)
{
 if (sub_step_name == "") return 0;
 try 
 {
   return sub_step_nbrs.at(sub_step_name);
 }
 catch (std::out_of_range& e)
 {
#ifdef DEBUG
   std::cerr << e.what() << std::endl;
#endif
   cout << "error no. HH002: ";// << sub_step_name;
 }
 return -1;
}


/**
 * collapse_open
 */
inline string html_helper::collapse_open(string parent_id, string title, int nbr, bool add_triangle, bool is_open, string xtra_body_class)
{
  string s, s_nbr = to_string(nbr), s_in = (is_open)?"in":"";
  switch (oConfig.layout)
  {
    case '2':
      s =  "\n<div class=\"panel panel-default\">";
      s = s +     "\n<div class=\"brightgreenBox panel-heading\">";
      s = s +        "<a  data-toggle=\"collapse\" data-parent=\"#" + parent_id + "\" data-target=\"#collapse" + s_nbr + "\">";
      s = s +            title;
      if (add_triangle)  s = s + "&nbsp;<span class=\"glyphicon glyphicon-triangle-bottom\"></span>";
      s = s +            "</a>";
      s = s +       "</div>";
      s = s +  "\n<div id=\"collapse" + s_nbr + "\" class=\"panel-collapse collapse " + s_in + "\">"; ///< note the "in": the jqplot chart won't render in hidden div's :-(
      s = s +     "\n<div class=\"panel-body " + xtra_body_class + "\">\n";
      break;
    case '1':
    default:
      s = "<div clas=\"alert-info\">\n";
      s = s + "<h1>" + title + "</h1>";      
  }
  return s;
}

/**
 * collapse_close
 */
inline string html_helper::collapse_close(string parent_id, int nbr, bool add_triangle)
{
  string s = "";
  switch (oConfig.layout)
  {
    case '2' :
      if (parent_id != "")
      {
	string s_nbr = to_string(nbr);
	s = "<p><a  data-toggle=\"collapse\" data-parent=\"#" + parent_id + "\" data-target=\"#collapse" + s_nbr + "\">";
	    s = s +            t_collapse;
	    if (add_triangle)  s = s + "&nbsp;<span class=\"glyphicon glyphicon-triangle-top\"></span>";
	    s = s +            "</a></p>";
      }
      s = s + "</div></div></div>\n"; 
      break;
    case '1':
    default:
      s = s + "</div>\n";
  }
  return s;
}


/**
 * footer
 */
void html_helper::footer(string tab_name, string extraInfo)
{
  int step     = get_step_nbr(tab_name);
  int sub_step = get_sub_step_nbr(tab_name);

//  cout << "<hr/>";
  if (extraInfo != "")
  {
    cout << endl;
    cout << "<br style=\"clear:left;\"/>";
    switch (oConfig.layout)
    {
      case '1' :
       cout << "<button class=\"btn btn-primary\" id=\"btnShow\">" << t_show_extra_info << "</button>&nbsp;";
       cout << "<button class=\"btn btn-primary\" id=\"btnHide\">" << t_hide_extra_info << "</button>";
       cout << "<div id=\"extraInfo\">" << t_extraInfo[extraInfo] << "</div>";
  	break;
      case '2' :
        bs_modal (t_show_extra_info + "&nbsp;<span class=\"glyphicon glyphicon-info-sign\"></span>", t_extraInfo[extraInfo]);
        break;
      default :
       cout << "<button class=\"btn btn-primary\" id=\"btnShow\">" << t_show_extra_info << "</button>&nbsp;";
       cout << "<button class=\"btn btn-primary\" id=\"btnHide\">" << t_hide_extra_info << "</button>";
       cout << "<div id=\"extraInfo\">" << t_extraInfo[extraInfo] << "</div>";
	break;
    }
  //if (oConfig.layout == '1') cout << "<br style=\"clear:left;\"/>";    
  }
  next_step(step, sub_step);
  cout << "<br style=\"clear:left;\"/>";    
  parse_breadcrumb(step, sub_step);
  cout << "<br style=\"clear:left;\"/>";    
  cout << "<div class=\"alert alert-warning\">" << t_warning << "</div>\n";
  cout << "</div>\n"; // close the mainBody div
  cout << "<div class=\"footer\">";
  cout << "<p>";
  if (oConfig.layout == '2')
  {
    cout << "<span class=\"glyphicon glyphicon-copyright-mark\"></span>";
  }
  else
  {
    cout << "&copy;";
  }
  cout << " Dr. Philippe De Brouwer (2015)</p>";
  cout << "</div>\n";
/*
#ifdef DEBUG
  int k, l;
  for (k = 1; k < NBR_TABS; k++){
    for (l = 1; l < NBR_SUB_TABS; l++){
      cout << "[k,l]:[" << to_string(k) << to_string(l) << "] = " << c_sub_tab_names[k-1][l-1] << "<br>\n";
    }
  }
#endif
*/

  cout << "</div>";


// placed at the end of the document in order to allow the page to load faster:
  
  /*cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/jquery.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/transition.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/alert.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/modal.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/dropdown.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/scrollspy.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/tab.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/tooltip.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/popover.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/button.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/collapse.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/carousel.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/typeahead.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/affix.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/holder/holder.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/google-code-prettify/prettify.js\"></script>";
  cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/application.js\"></script>";*/


  if (oConfig.show_social) show_social();
  
 #ifdef DEBUG
  cout << "<br>---------[DEBUG INFO]---------\n<br>" + debug_info << "<br>\n-------[END DEBUG INFO]-------\n<br>";
#endif

/*  int k;
  for (k = 1; k < 10; k++)
  {
    cout << "<br><br><b> " << steps[k]["name"] << "</b>";
    cout << "<BR>next_step (" << k << ",0) = " << get_next_step(k,0) << " -- get_next_sub_step = " << get_next_sub_step(k,0);
    cout << "<BR>next_step (" << k << ",1) = " << get_next_step(k,1) << " -- get_next_sub_step = " << get_next_sub_step(k,1);
    cout << "<BR>next_step (" << k << ",2) = " << get_next_step(k,2) << " -- get_next_sub_step = " << get_next_sub_step(k,2);
  }*/
  
//      cout << " <div id=\"waitgif\"></div>";  ///< show the wait-gif till the page is loaded

  cout << "</body>\n";  //close div-id = wrapper
  cout << "</html>";
}

/**
 * parse_date_time
 */
void html_helper::parse_date_time()
{
  time_t t = time(0);   // get time now
  struct tm * now = localtime( & t );
  cout << (now->tm_year + 1900) << '-' << (now->tm_mon + 1) << '-' <<  now->tm_mday;
}

/**
 * header_menu_bar
 */
void html_helper::header_menu_bar()
{
    cout << "<nav id=\"nav\"><ul>";
    cout << "<li><a href=\"" << oConfig.soft_dir << "\"><b>HOME</b></a></li>";
    cout << "<li><a href=\"" << oConfig.soft_dir << "/solutions.html\"><b>SOLUTIONS</b></a></li>";
    cout << "<li><a href=\"" << oConfig.soft_dir << "/further_info.html\"><b>BACKGROUND INFORMATION</b></a></li>";
    cout << "<li><a href=\"" << oConfig.soft_dir << "/about.html\"><b>ABOUT US</b></a></li>";
    cout << "<li><a href=\"" << oConfig.soft_dir << "/contact.html\"><b>CONTACT</b></a></li>";
    cout << "</ul></nav>\n";

    cout << "<div class=\"history\"><a HREF=\"/\">eFinancialPlanner</a>";
    cout << "&nbsp;<img src=\""<< oConfig.css_dir << "next.gif\" border=\"0\" width=\"5\" height=\"9\" alt=\"\" class=\"noPadding\">&nbsp;";
    cout << "<a HREF=\"" + oConfig.soft_url + "\">" << t_title << "</a></div>";
    cout << "\n";
    cout << "<div class=\"mainBody\" id=\"mainBodyAlone\"><div id=\"appWrapper\">";
}

/**
 * header
 *
 * addPlots --> adds the jqPlot sources to display graphs
 * addSavingsPlan --> adds the show/hide buttons for the savings plan
 */
void html_helper::header(int iid, bool addSavingsPlan, bool addPlots)
{
    if (iid != 0) cout << "Set-Cookie:iid=" << std::to_string(iid) << ";\n";
    cout << c_content_header;
    cout << c_doc_type;
    switch(oConfig.language)
    {
      case '1':
        cout << "\n<html lang=\"en-UK\">\n"; break;
      case '2':
        cout << "\n<html lang=\"en-US\">\n"; break;
      default:
        cout << "\n<html lang=\"en-UK\">\n";
    }
    cout << "<head>\n";
    cout << "<title>" << t_title << "</title>\n";
    cout << "<meta charset=\"utf-8\">\n";
    cout << "<meta name=\"Description\" content=\"Personal Financial Planning\">\n";
    cout << "<meta name=\"Keywords\" content=\"financial planning, Philippe, De Brouwer, Philippe De Brouwer, PFP, Personal Financial Plan, Behavioral Finance, Behavioural Finance, Dr. Philippe J.S. De Brouwer\">\n";
    cout << "<meta name=\"author\" content=\"Philippe De Brouwer\">\n";
    cout << "<LINK REL=\"icon\" HREF=\"favicon.ico\" TYPE=\"image/ico\">\n";
    cout << "<LINK REL=\"SHORTCUT ICON\" HREF=\"favicon.ico\">\n";
    
    /// === jquery
    cout << "<script src=\"" << oConfig.scripts_dir << "dist/jquery.min.js\"></script>\n";
    //cout << "<script class=\"include\" type=\"text/javascript\" src=\"http://ajax.googleapis.com/ajax/libs/jquery/1.9.1/jquery.min.js\"></script>";
    

    /// === jqplot
    if (addPlots)
    {
      cout << "<script src=\"" << oConfig.scripts_dir << "dist/jquery.jqplot.min.js\"></script>\n";
      cout << "<script src=\"" << oConfig.scripts_dir << "jqplot.pieRenderer.min.js\"></script>\n";
      cout << "<link rel=\"stylesheet\" type=\"text/css\" href=\"" << oConfig.css_dir << "jquery.jqplot.min.css\">\n";
      cout << "<style type=\"text/css\">.jqplot-data-label {color: #444;font-size: 1.1em;}</style>\n";
      cout << "<script src=\"" << oConfig.scripts_dir << "jqplot.customMarkerRenderer.js\"></script>\n";
    }

    
    /// === bespoke javascript    
    //cout << "<script type=\"text/javascript\" src=\"" << oConfig.scripts_dir << "calendarDateInput.js\"></script>\n";
    cout << "<script src=\"" << oConfig.scripts_dir << "goal_type_sh.js\"></script>\n";
    cout << "<script src=\"" << oConfig.scripts_dir << "extraInfo.js\"></script>\n";
    if (addSavingsPlan)  cout << "<script src=\"" << oConfig.scripts_dir << "savings_plan_sh.js\"></script>\n";
    
    /// === date-picker
    switch(oConfig.layout)
    {
        case '1':
            break;
        case '2':
            cout << "<link rel=\"stylesheet\" type=\"text/css\" href=\"" << oConfig.scripts_dir << "datepicker/css/datepicker.css\">\n";
            cout << "<script src=\"" << oConfig.scripts_dir << "datepicker/js/bootstrap-datepicker.js\"></script>\n";
    }
    

    /// === the presentation (bootstrap)
    switch(oConfig.layout)
    {
      case '1':
        cout << "<link rel=\"stylesheet\" type=\"text/css\" href=\"" << oConfig.css_dir << "base2.css\">\n"; 
	break;
      case '2':
        cout << "<link rel=\"stylesheet\" type=\"text/css\" href=\"" << oConfig.css_dir << "base1.css\">\n";
        cout << "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n";
        cout << "<link href=\"" << oConfig.css_dir << "bootstrap/css/bootstrap.css\" rel=\"stylesheet\" media=\"screen\">\n";
        cout << "<link href=\"" << oConfig.css_dir << "bootstrap/css/bootstrap-responsive.css\" rel=\"stylesheet\" media=\"screen\">\n";
        cout << "<link href=\"" << oConfig.css_dir << "bootstrap/css/bootstrap-theme.css\" rel=\"stylesheet\">\n"; 
	cout << "<script src=\"" << oConfig.css_dir << "bootstrap/js/bootstrap.min.js\"></script>";
//>>>>	cout << "<link rel=\"stylesheet\" type=\"text/css\" href=\"" << oConfig.css_dir << "base2_post.css\">\n";
        break;
      default:
        cout << "<link rel=\"stylesheet\" type=\"text/css\" href=\"" << oConfig.css_dir << "base2.css\">\n";
    }
    
    /// === fonts
    switch (oConfig.font_combination)
    {
      case '1' : //corben&Nobile
        cout << "<link href=\"http://fonts.googleapis.com/css?family=Corben:bold\" rel=\"stylesheet\" type=\"text/css\">";
        cout << "<style>h1, h2, h3, h4, h5, h6 {font-family: 'Corben', Georgia, Times, serif;}</style>";
        cout << "<link href=\"http://fonts.googleapis.com/css?family=Corben:bold\" rel=\"stylesheet\" type=\"text/css\">";
        cout << "<style>div, body, p {font-family: 'Nobile', Helvetica, Arial, sans-serif;}</style>";
	break;
      case '2' : //Droid Serif+Sans
        cout << "<link href=\"http://fonts.googleapis.com/css?family=Droid+Serif\" rel=\"stylesheet\" type=\"text/css\">";
        cout << "<style>h1, h2, h3, h4, h5, h6 {font-family: 'Dorid Serif', Georgia, Times, serif;}</style>";
        cout << "<link href=\"http://fonts.googleapis.com/css?family=Droid+Sans\" rel=\"stylesheet\" type=\"text/css\">";
        cout << "<style>div, body, p {font-family: 'Droid Sans', Helvetica, Arial, sans-serif;}</style>";
	break;
      case '3' : //Ubuntu + default
        cout << "<link href=\"http://fonts.googleapis.com/css?family=Ubuntu:bold\" rel=\"stylesheet\" type=\"text/css\">";
        cout << "<style>h1, h2, h3, h4, h5, h6 {font-family: 'Ubuntu', Georgia, Times, serif;}</style>";
        cout << "<style>div, body, p {font-family: sans-serif;}</style>";
	break;
      case '4' : //Ubuntu+Vollkorn
        cout << "<link href=\"http://fonts.googleapis.com/css?family=Ubuntu:bold\" rel=\"stylesheet\" type=\"text/css\">";
        cout << "<style>h1, h2, h3, h4, h5, h6 {font-family: 'Ubuntu', Georgia, Times, serif;}</style>";
        cout << "<link href=\"http://fonts.googleapis.com/css?family=Vollkorn\" rel=\"stylesheet\" type=\"text/css\">";
        cout << "<style>div, body, p {font-family: 'Vollkorn', Georgia, Times, Serif;}</style>";
	break;
      case '5' : //|Journal + default
        cout << "<link href=\"" << oConfig.css_dir << "fonts/journal/font.css\" rel=\"stylesheet\" type=\"text/css\">";
        cout << "<style>h1, h2, h3, h4, h5, h6 {font-weight:bold;font-family: 'JOURNAL', Georgia, Times, serif;}</style>";
        cout << "<style>h1{font-size:4.5em;}h2{font-size:3.5em;}h3{font-size:2.5em;}h4{font-size:2em;}h5{font-size:1em;}</style>";
	//body{font-size:10px;}
	
//        cout << "<link href=\"http://fonts.googleapis.com/css?family=Vollkorn\" rel=\"stylesheet\" type=\"text/css\">";
        cout << "<style>div, body, p {font-family: sans-serif;}</style>";
	break;
      case '6' : //|Journal + Gentium
        cout << "<link href=\"" << oConfig.css_dir << "fonts/journal/font.css\" rel=\"stylesheet\" type=\"text/css\">";
        cout << "<style>h1, h2, h3, h4, h5, h6 {font-weight:bold;font-family: 'JOURNAL', Georgia, Times, serif;}</style>";
        cout << "<style>h1{font-size:3.5em;}h2{font-size:2.5em;}h3{font-size:2em;}h4{font-size:1.75em;}h5{font-size:1.5em;}</style>";
        cout << "<link href=\"" << oConfig.css_dir << "fonts/gentium/font.css\" rel=\"stylesheet\" type=\"text/css\">";
	cout << "<style>body {font-size: 17px;}table.jqplot-table-legend {font-size:.75em;}</style>";
        cout << "<style>div, body, p {font-family: GentiumPlusW, sans-serif;}</style>";
	break;
	
      case '7' : //|Gentium + Gentium
        cout << "<link href=\"" << oConfig.css_dir << "fonts/gentium/font.css\" rel=\"stylesheet\" type=\"text/css\">";
        cout << "<style>h1, h2, h3, h4, h5, h6 {font-weight:bold;font-family: GentiumPlusW, sans-serif;}</style>";
	cout << "<style>body {font-size: 17px;}table.jqplot-table-legend {font-size:.75em;}</style>";
        //cout << "<style>h1{font-size:4.5em;}h2{font-size:3.5em;}h3{font-size:2.5em;}h4{font-size:2em;}h5{font-size:1em;}</style>";
        cout << "<style>div, body, p {font-family: GentiumPlusW, sans-serif;}</style>";
	break;

      default:
        cout << "<style>h1, h2, h3, h4, h5, h6 {font-family: Georgia, Times, serif;}</style>";
        cout << "<style>div, body, p {font-family: 'Droid Sans', Helvetica, Arial, sans-serif;}</style>";
    }
    cout << "";
    cout << "</head>\n";

    /// === body
    cout << "<body>\n";
    cout << " <div id=\"waitgif\"></div>";  ///< show the wait-gif till the page is loaded

    switch (oConfig.layout)
    {
      case '2':
	cout << "<div class=\"container-fluid\">";
      case '1':
      default:
        cout << "<div id=\"wrapper\">\n";
    }
    if (oConfig.parse_wrapper)     header_menu_bar();  ///< if it is not in an iframe, then the menu is parsed, otherwise we assume that it is done by the calling webpage
//    cout << h1(t_title + "/" + title);
//    cout << "<hr/>";

    if (error_message != "")
    {
      cout << "<div class=\"alert alert-warning\"><ul>" << error_message << "</ul>";
      cout << "</div>\n";   // close the alert alert-warning  div
      error_message = "";
    }
  if (std_message != "")
    {
      cout << "<div class=\"alert alert-info\"><ul>" << std_message << "</ul>";
      cout << "</div>\n";
      std_message = "";
    }

}

/**
 * show_home
 * 
 * the landing page of the software
 */
void html_helper::show_home()
{
/* long k;
   long fib=1, fibprev=1;
   cout << "<h2>Fibonacci numbers: </h2>";
   cout << fibprev;
   for (k = 1; k <= 75; k++) {
     cout << "\t--\t";
     cout << fib;
     fib = fib + fibprev;
     fibprev = fib - fibprev;
     }
   cout << "\r\n";
   */
   using namespace cgicc;
   Cgicc cgi;
   int isLogin;

   form_iterator uid = cgi.getElement("uid");
   if(uid != cgi.getElements().end()) {  isLogin = 1;} else { isLogin = 0;}

   cout << p("This simple process consists of three easy steps:");
   cout << "<img src=\"" << oConfig.www_dir << "/img/ranking.jpeg\" align=\"right\"/>";
   cout << ul();
   cout << li("<a href=\"" + oConfig.soft_url + "?a=rf\">Register</a> or <a href=\"" + oConfig.soft_url + "?a=lf\">Login</a>");
   if (isLogin == 0)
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
   cout << ul();

   // test for normal distributicgion
/*   cout << "<a href=\"" + oConfig.soft_url + "?1000+i.cf+a+20\">do do1()</a>";
   double a[] = {0.001, 0.01, 0.1, 0.5, 0.65, 0.9, 0.95, 0.98, 0.99, 0.999};
   cout << "<table border=\"1\"><tr><th>x</th><th>norminv(x)</th></tr>";
   for (k = 0; k < (sizeof(a)/sizeof(*a)); k++) {cout << "<tr><td>" << a[k] << "</td><td>" << norminv(a[k]) << "</td></tr>";}
   cout << "</table>";
   double b[] = {-5,-4,-3,-2,-1,0,1,2,3,4,5};
   cout << "<table border=\"1\"><tr><th>x</th><th>phi(x)</th></tr>";
   for (k = 0; k < (sizeof(b)/sizeof(*b)); k++) {cout << "<tr><td>" << b[k] << "</td><td>" << phi(b[k]) << "</td></tr>";}
   cout << "</table>";
*/
}


/* *************************************************************************
 * get_string
 * ************************************************************************/
string html_helper::get_string(const std::string& varName)
{
  try
  {
    Cgicc formData;
    form_iterator fvalue1 = formData.getElement(varName);
    if( !fvalue1->isEmpty() && fvalue1 != (*formData).end()) {return **fvalue1;} else {return "";}
  }
  catch(exception& e) { cout << "**ERROR!!**\n";   return "ERROR";}
}

/**
 * navbar_start
 * 
 * open the environment in which the navigation bar will reside
 * 
 */
inline void html_helper::navbar_start()
{
  switch (oConfig.layout)
     {
       case '2'  :
         bs_navbar_start();
       break;
       case '1' :
       default :
         cout << "<ul class=\"nav-tabs\">";
       break;
      }
}

/**
 * navbar_item
 * 
 * adds one item to the navigation bar
 */
inline void html_helper::navbar_item(int k, string usr_name, string tab_name)
{
  int l;
  int selected_sub    = get_sub_step_nbr(tab_name);
  int active_tab_nbr  = get_step_nbr(tab_name);
  bool produce_sublist, is_active, is_disabled;
  string the_url;

  is_active   = (k == active_tab_nbr)?true:false;
  is_disabled = ((usr_name == "") && (steps[k]["must_login"] == "Y"))?true:false;
  the_url     = ((usr_name == "") && (steps[k]["must_login"] == "Y"))?"&#35":steps[k]["url"];
  string wait_gif_class = (k >= SHOW_WAITGIF_FROM)?" class=\"showWaitGif\"":"";  //including the space!

  switch (oConfig.layout)
     {
       case '2'  :    // bootstrap
       {
          cout << "<li role=\"presentation\" class=\"";
	  if (is_active)
	  {
	    cout << "active";
	  }
	  else if (is_disabled)
	  {
	    cout << "disabled ";
	  }
	  if (sub_step_exists(k,1) && oConfig.layout == '2')
	  {
	    cout << " dropdown\"><a class=\"dropdown-toggle\" data-toggle=\"dropdown\" href=\"#\" role=\"button\" aria-expanded=\"false\">" << steps[k]["name"] <<  "<span class=\"caret\"></span></a>";
	  }
	  else
	  {
	  cout << "\"><a" << wait_gif_class << "  href=\"" << the_url << "\">" << steps[k]["name"] << "</a>";;
	  }
	  produce_sublist = (sub_step_exists(k,1))?true:false;  //this must be here as it can depend on the presentation
	  if (produce_sublist)
	  {
	  if (sub_step_exists(k,1) && oConfig.layout == '2')
	  {
	    cout << "<ul class=\"dropdown-menu\" role=\"menu\">";
	  }
	  else  
	  {
	    cout << "<ul>";
	  }

	    for (l = 1; (l <= NBR_SUB_TABS) && (sub_step_exists(k,l)); l++)
		{
		  cout << "<li><a " << wait_gif_class << " href=\"" << sub_steps[k][l]["url"] << "\"";
		  if (l == selected_sub) {cout << " class=\"active\" ";}
		  cout << ">" << sub_steps[k][l]["name"] << "</a></li>";
		}
		cout << "</ul>";
	    }
	  cout << "</li>\n";
       }
       break;
       case '1':
       default :
         {
          cout << "<li role=\"presentation\" class=\"";
	  if (is_active)
	  {
	    cout << "active";
	  }
	  else if (is_disabled)
	  {
	    cout << "disabled ";
	  }
	  if (sub_step_exists(k,1) && oConfig.layout == '2')
	  {
	    cout << " dropdown\"><a class=\"dropdown-toggle\" data-toggle=\"dropdown\" href=\"#\" role=\"button\" aria-expanded=\"false\">" << steps[k]["name"] <<  "<span class=\"caret\"></span></a>";
	  }
	  else
	  {
	  cout << "\"><a href=\"" << the_url << "\">" << steps[k]["name"] << "</a>";;
	  }
          produce_sublist = (k == active_tab_nbr && sub_step_exists(k,1))?true:false;
	  if (produce_sublist)
	  {
	  if (sub_step_exists(k,1) && oConfig.layout == '2')
	  {
	    cout << "<ul class=\"dropdown-menu\" role=\"menu\">";
	  }
	  else  
	  {
	    cout << "<ul>";
	  }

	    for (l = 1; (l <= NBR_SUB_TABS) && (sub_step_exists(k,l)); l++)
		{
		  cout << "<li><A href=\"" << sub_steps[k][l]["url"] << "\"";
		  if (l == selected_sub) {cout << " class=\"active\" ";}
		  cout << ">" << sub_steps[k][l]["name"] << "</a></li>";
		}
		cout << "</ul>";
	    }
	  cout << "</li>\n";
       }
       break;
      }
       
}

/**
 * navbar_end
 * 
 * ends the navbar environment
 */
inline void html_helper::navbar_end()
{
   switch (oConfig.layout)
     {
       case '2'  :
         bs_navbar_end();
       break;
       case '1' :
       default :
         cout << "</ul>";
       break;
      }
}

/**
 * navbar_box
 * 
 * parses the box in that contains the username, links to my_account, Disclaimers, etc.
 */
inline void html_helper::navbar_box(int k, string usr_name)
{
  if (usr_name == "") return;  // no box if no user logged in as this is mainly for account management

  switch (oConfig.layout)
  {
    case '2' :
    {
      cout << "<ul class=\"nav navbar-nav navbar-right\">";        
      cout << "<li class=\"dropdown\">";
      cout <<   "<a href=\"#\" class=\"dropdown-toggle\" data-toggle=\"dropdown\" role=\"button\" aria-haspopup=\"true\" aria-expanded=\"false\">" << usr_name << "&nbsp;<span class=\"caret\"></span></a>";
      cout <<     "<ul class=\"dropdown-menu\">";
      for (k=0; k < NBR_RIGHT_MENU;k++)
	{
	  cout << "<li><a href=\"" << c_right_menu_urls[k] << "\">" << c_right_menu_names[k] << "</a></li>";
	}      
      cout <<   "</ul>";
      cout <<  "</li>";  //of the first menu item
      cout <<  "</ul>";  // close the right-menu
    }
   break;
   case '1':
   default :
   {
      cout << "<span class=\"floatRight\">";       
      cout << "logged in as: <i>" << usr_name << "</i>&nbsp;&nbsp;<br>" ;
      for (k=0; k < NBR_RIGHT_MENU;k++)
	{
	  cout << "<a href=\"" << c_right_menu_urls[k] << "\">" << c_right_menu_names[k] << "</a> &nbsp;&nbsp;";
	}
      cout << "</span>";
   }
   break;
  }
}


/**
 * show_toolBar
 */
void html_helper::show_toolBar(string tab_name , string usrName)
{
  int k;
  int selected  = get_step_nbr(tab_name);
  int selected_sub    = get_sub_step_nbr(tab_name);

  //open the nav-bar
  navbar_start();
  //place each item of the nav-bar 
  
  for (k = 1; k <= NBR_TABS; k++)
    {      
      navbar_item(k, usrName, tab_name);
    }
  
  // -- the box with account related links
  switch (oConfig.layout)
  {
    case '2' :
      bs_navbar_end1();
      navbar_box(k, usrName);
//      navbar_end();
      bs_navbar_end2();

      break;
    case '1':
    default :
      navbar_end();
      navbar_box(k, usrName);
      break;
  }   

  cout << "<br style=\"clear:all;\"/>";

  parse_title(selected, selected_sub);
  /*
   * 
  cout << "<div class=\"nav\"><table class=\"toolBar\"><tr>";
  for (k = 1; k <= NBR_TABS; k++)
  {
    if (first) {first = false;} else {cout << "<td class=\"toolBarArrow\">&nbsp;</td>";}
    cout << "<TD class=";
    if (actives[k-1] == '0')
    {cout << "\"toolBarInactive\">" << c_tab_names[k-1] << "</TD>\n";}
    else
      {
      if (k == selected) {cout << "\"toolBarSelected\"";} else {cout << "\"toolBar\"";}
      cout << "><A class=\"toolBar\" href=\"" << c_tab_urls[k-1] << "\">" << c_tab_names[k-1] << "</A></TD>\n";
      }
  }
  cout << "</tr></table></div>\n";*/
//  parse_breadcrumb(selected, selected_sub);

}

/**
 * next_step
 */
void html_helper::next_step(int stepNbr, int subStepNbr)
{
  if (stepNbr != 0)
  {
/*    cout << "<div class=\"nextStep\"><h2><img src=\"" << oConfig.css_dir << "arrow_right.svg\" width=\"100px\" height=\"12px\" >NEXT STEP: <a href=\"";
    if (subStepNbr == 0)
      {cout << c_tab_urls[stepNbr] << "\">" << c_tab_names[stepNbr];}
      else
      {cout << c_sub_tab_urls[stepNbr-1][subStepNbr] << "\">" << c_sub_tab_names[stepNbr-1][subStepNbr];}
    cout << "</a></h2></div>";
  }*/

    int prevSubStepNbr = get_prev_sub_step(stepNbr,subStepNbr);
    int prevStepNbr    = get_prev_step(stepNbr,subStepNbr);
    int nextSubStepNbr = get_next_sub_step(stepNbr,subStepNbr);
    int nextStepNbr    = get_next_step(stepNbr,subStepNbr);
    string wait_gif_class = (stepNbr >= SHOW_WAITGIF_FROM)?" showWaitGif":"";  //including the space!
    
    if (prevStepNbr != 0)
    {
      string back_symbol;
      switch (oConfig.layout)
       {
	 case '1' : 
//	   back_symbol = "<img src=\"" + oConfig.css_dir + "arrow_left.svg\" width=\"32px\" height=\"12px\" >";
       back_symbol = "&larr;";
	   break;
	 case '2' : 
	   back_symbol = "<span class=\"glyphicon glyphicon-step-backward\"></span>"; 
	   break;
	 default : 
	   back_symbol = " <span class=\"glyphicon glyphicon-step-forward\"></span>"; 
	   break;
       }
      
      cout << "\n<a  class=\"btn btn-default" << wait_gif_class << "\" href=\""; 
      if (prevSubStepNbr == 0)
	{
	  cout << steps[prevStepNbr]["url"] << "\">"<< back_symbol << t_prev_step << ": " << steps[prevStepNbr]["name"];
	}
	else
	{
	  cout << sub_steps[prevStepNbr][prevSubStepNbr]["url"] << "\">" << back_symbol << t_prev_step << ": " << sub_steps[prevStepNbr][prevSubStepNbr]["name"];
	}
      cout << "</a>\n";
    }

    
    if (nextStepNbr != 0)
    {
      cout << "\n<a class=\"btn btn-primary" << wait_gif_class << "\" href=\""; 
      if (nextSubStepNbr == 0)
	{
	  cout << steps[nextStepNbr]["url"] << "\">" << t_next_step << ": " << steps[nextStepNbr]["name"];
	}
	else
	{
	  cout << sub_steps[nextStepNbr][nextSubStepNbr]["url"] << "\">"  << t_next_step << ": " << sub_steps[nextStepNbr][nextSubStepNbr]["name"];
	}
       switch (oConfig.layout)
       {
	 case '1' : 
         //cout << "<img src=\"" << oConfig.css_dir << "arrow_right.svg\" width=\"150px\" height=\"12px\" >";
         cout << "&rarr;";
         break;
	 case '2' : cout << "<span class=\"glyphicon glyphicon-step-forward\"></span>"; break;
	 default : cout << " <span class=\"glyphicon glyphicon-step-forward\"></span>"; break;
       }
      cout << "</a>\n";
    }
    
  }
}

/**
 * aside
 */
void html_helper::aside(const string& textLine)
{
  if (oConfig.show_aside)
  {
    srand (time(NULL));          //initialize random seed
    int iRand = rand() % oConfig.photos_phdb.size() + 1;  //  generate random photo number
    cout << "<aside>";
    cout << "<img src=\"" << oConfig.img_dir << oConfig.photos_phdb.find(iRand)->second;
    cout << "\" alt=\"Philippe's picture\" align=\"center\" width=\"100px\">";
    cout << "<p>&quot;" << textLine << "&quot;</p>";
    show_social() ;
    cout << "</aside>\n";
  }
  else {}
}

/**
 * show_social shows the badges for the social media (with underlying links to follow, etc.)
 */
void html_helper::show_social()
{
  cout << "<br><div id=\"share\">";
  cout << "<script src=\"//platform.linkedin.com/in.js\" type=\"text/javascript\">lang: en_US</script><script type=\"IN/Share\" data-counter=\"right\"></script>";
  cout << "<div id=\"fb-root\"></div>";
  cout << "<script>(function(d, s, id) {";
  cout << "    var js, fjs = d.getElementsByTagName(s)[0];";
  cout << "    if (d.getElementById(id)) return;";
  cout << "    js = d.createElement(s); js.id = id;";
  cout << "    js.src = \"//connect.facebook.net/en_GB/all.js#xfbml=1\";";
  cout << "    fjs.parentNode.insertBefore(js, fjs);";
  cout << "  }(document, 'script', 'facebook-jssdk'));</script>";
  cout << "<div class=\"fb-like\" data-href=\"" << oConfig.soft_url << "\" data-layout=\"button\" data-action=\"like\" data-show-faces=\"false\" data-share=\"true\"></div></div>";
}

/**
 * parse_breadcrumb
 *
 * parse the breadcrumb given the location as tab, subtab
 */
void html_helper::parse_breadcrumb(int tab, int sub_tab)
{
  switch (oConfig.layout)
  {
    case '2' :
	cout << "<ol class =\"breadcrumb\">";
	cout << "<li>" << t_breadcrumb << "</li>";
	cout << "<li><a HREF=\"" << oConfig.wrapper_url << "\">" << oConfig.wrapper_name << "</a></li>";
	cout << "<li><a HREF=\"" << oConfig.soft_url << "\">" << oConfig.soft_name << "</a></li>";
	cout << "<li><a HREF=\"" << steps[tab]["url"] << "\">" << steps[tab]["name"] << "</a></li>";
	if (tab != 0 && sub_tab != 0)  ///< if there is a sub-tab, then show it
	{
	  cout << "<li><a HREF=\"" << sub_steps[tab][sub_tab]["url"] << "\">" << sub_steps[tab][sub_tab]["name"] << "</a></li>";
	}
	cout << "</ol>";
	cout << "<br style=\"clear:left;\"/>";
    break;
    case '1' :
    default  :
        cout << "<div class=\"breadcrumb\">" << t_breadcrumb;
	cout << "<a HREF=\"" << oConfig.wrapper_url << "\">" << oConfig.wrapper_name << "</a>" << c_arrow;
	cout << "<a HREF=\"" << oConfig.soft_url << "\">" << oConfig.soft_name << "</a>";
	cout << "" << c_arrow << "<a HREF=\"" << steps[tab]["url"] << "\">" << steps[tab]["name"] << "</a>";
	if (tab != 0 && sub_tab != 0)  ///< if there is a sub-tab, then show it
	{
	  cout << c_arrow;
	  cout << "<a HREF=\"" << sub_steps[tab][sub_tab]["url"] << "\">" << sub_steps[tab][sub_tab]["name"] << "</a>";
	}
	cout << "</div>";
	cout << "<br style=\"clear:all;\"/>";
    break;
  }
}


/**
 * parse_title
 *
 * parses the title section to cout, given the location as tab, subtab
 */
void html_helper::parse_title(int tab, int sub_tab)
{
//  cout << "<BR>tab=" << tab << "   sub_tab=" << sub_tab;
  cout << "<br style=\"clear:all;\"/>\n";
  auto outerIt = steps.find(tab);
  if (outerIt != steps.end())
  {
    auto innerMapPtr = outerIt->second;
    const string KeyInner = "title";
    auto innerIt = innerMapPtr.find(KeyInner);
    if (innerIt != innerMapPtr.end()) cout << "<h1>" << steps[tab]["title"] << "</h1>";
  }
  cout << t_after_title[steps[tab]["name"]];
  auto outer2It = sub_steps.find(tab); // go look in the sub-step
  if (outer2It != sub_steps.end())
  {
    auto innerMapPtr = outer2It->second;
    const int KeyInner2 = sub_tab;
    auto innerIt = innerMapPtr.find(KeyInner2);
    if (innerIt != innerMapPtr.end()) 
    {
      auto inner2MapPtr = innerIt->second;
      const string KeyInner3 = "title";
      auto inner2It = inner2MapPtr.find(KeyInner3);
      if (inner2It != inner2MapPtr.end()) cout << "<h2>" << sub_steps[tab][sub_tab]["title"] << "</h2>";
    }
  }
 cout << endl;
}



/**
 * cout_box_color
 * 
 * sends the appropriate class (for the div surrounding a goal)
 */
void html_helper::cout_box_color(string the_color)
{
     if (the_color == "brightgreen")   cout << "brightgreenBox";
      else if (the_color == "green")   cout << "greenBox";
      else if (the_color == "amber")   cout << "amberBox";
      else if (the_color == "red")     cout << "redBox";
      else if (the_color == "darkred") cout << "darkredBox";
      else {cout << "amberBox";}
}

/**
 * get_box_color_class
 */
string html_helper::get_box_color_class(string the_color)
{
  string s;
  if (the_color == "brightgreen")  s = "brightgreenBox";
  else if (the_color == "green")   s = "greenBox";
  else if (the_color == "amber")   s = "amberBox";
  else if (the_color == "red")     s = "redBox";
  else if (the_color == "darkred") s = "darkredBox";
  else {s = "amberBox";}
  return s;
}

/**
 * get_glyphicon
 */
string html_helper::get_glyphicon(string the_color)
{
  string s;
  switch (oConfig.layout)
  {
    case '2' :
      s = "<span class=\"";
      if (the_color == "brightgreen")  s = s + "glyphicon glyphicon-thumbs-up";
      else if (the_color == "green")   s = s + "glyphicon glyphicon-thumbs-up";
      else if (the_color == "amber")   s = s + "glyphicon glyphicon-alert";
      else if (the_color == "red")     s = s + "glyphicon glyphicon-thumbs-down";
      else if (the_color == "darkred") s = s + "glyphicon glyphicon-thumbs-down";
      else {s = s + "glyphicon";}
      s = s + "\"></span>";
      break;
    case '1' :
    default:
      if (the_color == "brightgreen")  s = ":-D";
      else if (the_color == "green")   s = ":-)";
      else if (the_color == "amber")   s = ":-|";
      else if (the_color == "red")     s = ":-(";
      else if (the_color == "darkred") s = ":'-(";
      else {s = ":-?";}
      break;
  }
  return s;
}



/**
 * terms_of_use
 */
inline string html_helper::terms_of_use()
{
  string s = "<a href=\"" + oConfig.soft_url + "?a=d#use\">Terms of Use</a>";
  return s;
}

/**
 * privacy_policy
 */
inline string html_helper::privacy_policy()
{
  string s = "<a href=\"" + oConfig.soft_url + "?a=d#privacy\">Privacy Policy</a>";
  return s;
}

/**
 * terms_of_use
 */
inline string html_helper::cookie_policy()
{
  string s = "<a href=\"" + oConfig.soft_url + "?a=d#cookie\">Cookie Policy</a>";
  return s;
}
