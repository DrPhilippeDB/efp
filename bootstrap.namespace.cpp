namespace bootstrap
{
  void bs_modal(string title, string content, string id = "myModal", string b1_text = "", string b1_url = "");
  void bs_navbar_start();
  void bs_navbar_item(string my_text = "", string my_url = "#", bool is_active = false);
  void bs_navbar_end();
  void bs_navbar_end1();
  void bs_navbar_end2();
}


/**
 * bs_modal
 * 
 * bootstrap::modal --> generates a modal box within the bootstrap framework
 */
inline void bootstrap::bs_modal(string title, string content, string id, string b1_text, string b1_url)
{// btn-lg
  cout << "<button class=\"btn btn-default\" data-toggle=\"modal\" data-target=\"#" << id << "\">";
  cout << title << "</button>";
  cout << "<div class=\"modal fade\" id=\"" << id << "\" tabindex=\"-1\" role=\"dialog\" aria-labelledby=\"" << id + "label" << "\" aria-hidden=\"true\">";
  cout <<   "<div class=\"modal-dialog\">";
  cout <<     "<div class=\"modal-content\">";
  cout <<       "<div class=\"modal-header\">";
  cout <<          "<button type=\"button\" class=\"close\" data-dismiss=\"modal\" aria-hidden=\"true\">&times;</button>";
  cout <<          "<h4 class=\"modal-title\" id=\"" << id + "label" << "\">" << title << "</h4>";
  cout <<        "</div>";
  cout <<        "<div class=\"modal-body\">" << content << "</div>";
  cout <<        "<div class=\"modal-footer\">";
  cout <<          "<button type=\"button\" class=\"btn btn-default\" data-dismiss=\"modal\">Close</button>";
  if (b1_text != "") cout << "<a href=\"" << b1_url << "\" class=\"btn btn-primary\">" << b1_text << "</button>";
  //<button type=\"button\" class=\"btn btn-primary\">" << b1_text << "</button>";
  cout <<         "</div>";
  cout <<       "</div>";// <!-- /.modal-content -->
  cout <<     "</div>";//<!-- /.modal -->";
  cout <<     "</div>";//<!-- /.modal -->";
}

/**
 * bs_navbar_start
 * 
 * opens the environment in which the nav-bar can be p
 */
inline void bootstrap::bs_navbar_start()
{
  cout << "<nav class=\"navbar navbar-default\">";
  cout << "<div class=\"container-fluid\">";
  cout << "<div class=\"navbar-header\">";
  
  cout << "<button type=\"button\" class=\"navbar-toggle collapsed\" data-toggle=\"collapse\" data-target=\"#pfp-menu\" aria-expanded=\"false\">";
  cout   << "<span class=\"sr-only\">Toggle navigation</span>";
  cout   << "<span class=\"icon-bar\"></span>";
  cout   << "<span class=\"icon-bar\"></span>";
  cout   << "<span class=\"icon-bar\"></span>";
  cout   << "</button>";
  
  cout << "<a class=\"navbar-brand\" href=\"#\"><img class=\"noPadding\" src=\"" << oConfig.img_dir << "ginkgo.png\" width=\"50px\"></a>";
  cout << "</div>";
  
  // here follows the nav-items
  cout << "<div class=\"collapse navbar-collapse\" id=\"pfp-menu\">";  
  cout << "<ul class=\"nav nav-tabs\">";
}
/**
 * bs_navbar_end1
 * 
 * closes the environment in which the nav-bar can be put
 */
inline void bootstrap::bs_navbar_end1()
{
  cout << "</ul>";
}
/**
 * bs_navbar_end2
 * 
 * closes the environment in which the nav-bar can be put
 */
inline void bootstrap::bs_navbar_end2()
{
  cout << "</div>";
  cout << "</div>";  
  cout << "</nav>";
}
/**
 * bs_navbar_end
 * 
 * closes the environment in which the nav-bar can be put
 */
inline void bootstrap::bs_navbar_end()
{
  bs_navbar_end1();
  bs_navbar_end2();
}
/**
 * bs_navbar_item
 * 
 * shows one item in a navigation bar
 */
inline void bootstrap::bs_navbar_item(string my_text, string my_url, bool is_active)
{
  cout << "<li role=\"presentation\" ";
  if (is_active) {cout << "class=\"active\"";}
  cout << "><a href=\"" << my_url << "\">" << my_text << "</a></li>";
}