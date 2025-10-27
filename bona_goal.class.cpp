/*
 *
 * class goal_di == database interface for goal
 *
 * copyright: (c) Philippe De Brouwer 2014
 *
 * last modification:
 *
 */

class goal: public bona
{
public:
  goal();
};


/**********************************************
 * goal
 * CONSTRUCTOR
 * ********************************************/
goal::goal()
{
  int i;
  tbl_name = oConfig.tbl_prefix + "_goals";
  class_name = "goal";
  action_ref = "g";
  order_by   = "priority ASC"; ///< note: this must be the exact column name in the database, when no ordering is required: leave empty ""
  i=1;
  tbl[i].column_name = "goal_id";
  tbl[i].post_code   = "gid";
  tbl[i].placeholder = "";
  tbl[i].col_type    = 'i';
  tbl[i].input_type  = "hidden";
  i++;
  tbl[i].column_name = "investor";
  tbl[i].post_code   = "iid";  //this will be overwritten by Apache with the hidden iid in the form!
  tbl[i].placeholder = "";
  tbl[i].col_type    = 'i';
  tbl[i].input_type  = "hidden";
  i++;
  tbl[i].column_name = "description";
  tbl[i].post_code   = "desc";
  tbl[i].label       = "Goal Description";
  tbl[i].placeholder = "describe the goal in your own words";
  tbl[i].col_type    = 's';
  tbl[i].input_type  = "text";
  defList[tbl[i].column_name] = i;
  i++;
  tbl[i].column_name = "goal_type";
  tbl[i].post_code   = "gtype";
  tbl[i].label       = "Goal Type";
  tbl[i].placeholder = "1";
  tbl[i].col_type    = 's';
  tbl[i].input_type  = "dropDown";
  tbl[i].drop_down_table     = oConfig.tbl_prefix + "_goal_types";
  tbl[i].drop_down_keyField  = "goal_type_id";
  tbl[i].drop_down_keyFieldQuote = "'";
  tbl[i].drop_down_showField = "description";
  tbl[i].drop_down_default   = "1";
  defList[tbl[i].column_name] = i;
  i++;
  tbl[i].column_name = "realization_age";
  tbl[i].post_code   = "when";
  tbl[i].label       = "Age of<br>Realization";
  tbl[i].placeholder = "66";
  tbl[i].col_type    = 'i';
  tbl[i].input_type  = "number";
  i++;
  tbl[i].column_name = "from_date";
  tbl[i].post_code   = "fdt";
  tbl[i].label       = "From Date";
  tbl[i].placeholder = "2025-12-25";
  tbl[i].col_type    = 'd';
  tbl[i].input_type  = "date";
  defList[tbl[i].column_name] = i;
  i++;
  tbl[i].column_name = "till_date";
  tbl[i].post_code   = "tdt";
  tbl[i].label       = "Till Date";
  tbl[i].placeholder = "2030-12-25";
  tbl[i].col_type    = 'd';
  tbl[i].input_type  = "date";
  tbl[i].show_with_previous  = true;
  defList[tbl[i].column_name] = i;
  i++;
  tbl[i].column_name = "frequency";
  tbl[i].post_code   = "freq";
  tbl[i].label       = "Frequency";
  tbl[i].placeholder = "";
  tbl[i].col_type    = 's';
  tbl[i].input_type  = "dropDown";
  tbl[i].drop_down_table     = oConfig.tbl_prefix + "_frequencies";
  tbl[i].drop_down_keyField  = "frequency_id";
  tbl[i].drop_down_keyFieldQuote = "'";
  tbl[i].drop_down_showField = "frequency_name";
  tbl[i].drop_down_default   = "M";
  tbl[i].show_with_previous  = true;
  defList[tbl[i].column_name] = i;
  i++;	
  tbl[i].column_name = "amount";
  tbl[i].post_code   = "amt";
  tbl[i].label       = "Amount";
  tbl[i].placeholder = "10000";
  tbl[i].col_type    = 'f';
  tbl[i].input_type  = "number";
  i++;
  tbl[i].column_name = "currency";
  tbl[i].post_code   = "curr";
  tbl[i].label       = "Currency";
//??  tbl[i].placeholder = "5000";
  tbl[i].col_type    = 's';
  tbl[i].input_type  = "dropDown";
  tbl[i].drop_down_table     = oConfig.tbl_prefix + "_currencies";
  tbl[i].drop_down_keyField  = "currency_id";
  tbl[i].drop_down_keyFieldQuote = "'";
  tbl[i].drop_down_showField = "currency_id";
  tbl[i].drop_down_default   = "EUR";
  i++;
  tbl[i].column_name = "max_shortfall";
  tbl[i].post_code   = "msf";
//  tbl[i].label       = "Max Shortfall";
  tbl[i].placeholder = "1000";
  tbl[i].col_type    = 'f';
  tbl[i].input_type  = "hidden";
  i++;
  tbl[i].column_name = "priority";
  tbl[i].post_code   = "imp";
  tbl[i].label       = "Priority";
  tbl[i].placeholder = "number from 1 (highest) to 10 (lowest)";
  tbl[i].col_type    = 'i';
  tbl[i].input_type  = "number";
  /*
  i++;
  tbl[i].column_name = "need_level";
  tbl[i].post_code   = "nlev";
  tbl[i].label       = "Need Level";
  tbl[i].placeholder = "";
  tbl[i].col_type    = 'i';
  tbl[i].input_type  = "dropDown";
  tbl[i].drop_down_table     = oConfig.tbl_prefix + "_need_levels";
  tbl[i].drop_down_keyField  = "need_level_id";
  tbl[i].drop_down_keyFieldQuote = "";
  tbl[i].drop_down_showField = "description";
  //tbl[i].drop_down_default   = "1";
  */
  tbl[1].set_value(0);  // to initialize the goal_id to zero (avoid NULLs)
}
