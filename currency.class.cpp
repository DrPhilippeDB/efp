class cls_currency
{
  public:

    string entity;
    string currency_name;
    string currency_id;   ///< eg. EUR, USD, etc.
    //char   symbol;
    
    string dropDown_currency(string defaultCurr = "EUR", bool only_base_curr = false);
    bool  set_curr(string the_curr);
    float to_curr(float amnt, string the_curr);
    float conversion_factor(string from_curr, string to_curr);
};

/*************************************
 * dropDown_currency
 *
 * ***********************************/
string cls_currency::dropDown_currency(string defaultCurr,bool only_base_curr)
{
  string s, sSQL;

  s = s + "<select required name=\"currency\">";
  sSQL = "SELECT currency_id FROM " + oConfig.tbl_prefix + "_currencies";
  if (only_base_curr) sSQL = sSQL + " WHERE is_base_curr";
  sSQL = sSQL + ";";
  db.res = db.stmt->executeQuery(sSQL);
  while (db.res->next())
  {
    s = s + "<option value=\"" + db.res->getString("currency_id") + "\"";
    if (db.res->getString("currency_id") == defaultCurr) {s = s + " selected "; }
    s = s + ">" + db.res->getString("currency_id") + "</option>";
  }
   s = s + "</select>";
   return s;
}

/**
 * set_curr
 *
 * checks if the currency_id give n is a valid currency, if yes currency_id is set and true returned
 */
bool cls_currency::set_curr(string the_curr)
{
  string s;
  db_helper this_db;
  //s = "SELECT COUNT(*) AS EXIST_NBR from " + oConfig.tbl_prefix + "_currencies WHERE currency_id = '" + the_curr + "';";
  s = "SELECT currency_id FROM " + oConfig.tbl_prefix + "_currencies WHERE currency_id = '" + the_curr + "';";
  this_db.res = this_db.stmt->executeQuery(s);
  if(this_db.res->rowsCount() == 1)
  {
    this->currency_id = the_curr;
    return true;
  }
  else
  {
    error_message = error_message + "<li>ERRNO3411</li>";
    return false; //table not found ;-)
  }
  error_message = error_message + "<li>ERRNO3412</li>";
  return false; //table not found ;-)
}

/**
 * to_curr
 * 
 * converts a given amount to the given currency
 */
inline float cls_currency::to_curr(float amnt, string to_curr)
{  
  if (to_curr == this->currency_id) { return amnt; }
  db_helper this_db;
  string s;
  
  /// step 1: convert to EUR
  s = "SELECT * FROM " + oConfig.tbl_prefix + "_currencies WHERE currency_id = '" + this->currency_id + "';";
  this_db.res = this_db.stmt->executeQuery(s);
  if (this_db.res->next())
  {
    amnt = amnt * atof(this_db.res->getString("eur_p_one").c_str());
  }
  else
  {
    error_message = error_message + "<li>ERRNO.C.1011: invalid start currency</li>";
    return 0; //no currency
  }  

  /// step 2: if necessary convert from EUR to another currency
  if (to_curr != "EUR")
  {
    s = "SELECT * FROM " + oConfig.tbl_prefix + "_currencies WHERE currency_id = '" + to_curr + "';";
    this_db.res = this_db.stmt->executeQuery(s);
    if (this_db.res->next())    
    {
      amnt = amnt * atof(this_db.res->getString("one_p_eur").c_str());
    }
    else 
    {
      error_message = error_message + "<li>ERRNO.C.1010: invalid destiny currency in to_curr</li>";
      return 0;
    }
  }
  
  /// step 3: return the result
  return amnt;
}

