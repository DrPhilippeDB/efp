/*
 *
 * class cash_flow
 *
 * copyright: (c) Philippe De Brouwer 2014
 *
 * last modification:
 *
 */

class cash_flow: public bona
{
public:
  // -- the specific fields ready to use. ... unless we can make the tbl map map::<string, column> so that we can reference
  // the tbl by tbl['currency'] ... but can we still use the indexing then? XXX
  
/*  string get_description();
  float  get_amount();
  string get_currency();
  tm     get_from_date();
  tm     get_till_date();
  string get_frequency();*/

  cash_flow(); // the CONSTRUCTOR
};


/**********************************************
 * cash_flow
 * CONSTRUCTOR
 * ********************************************/
cash_flow::cash_flow()
{
  int i;
  tbl_name = oConfig.tbl_prefix + "_cash_flows";
  class_name = "cash_flow";
  action_ref = "c";
  i=1;
  tbl[i].column_name = "cash_flow_id";
  tbl[i].post_code   = "cid";
  tbl[i].placeholder = "";
  tbl[i].col_type    = 'i';
  tbl[i].input_type  = "hidden";
  defList[tbl[i].column_name] = i;
  i++;
  tbl[i].column_name = "investor";
  tbl[i].post_code   = "iid";
  tbl[i].placeholder = "";
  tbl[i].col_type    = 'i';
  tbl[i].input_type  = "hidden";
  defList[tbl[i].column_name] = i;
  i++;
  tbl[i].column_name = "description";
  tbl[i].post_code   = "desc";
  tbl[i].label       = "Description";
  tbl[i].placeholder = "describe the cash_flow in your own words";
  tbl[i].col_type    = 's';
  tbl[i].input_type  = "text";
  defList[tbl[i].column_name] = i;
  i++;
  tbl[i].column_name = "amount";
  tbl[i].post_code   = "amt";
  tbl[i].label       = "Amount";
  tbl[i].placeholder = "10000";
  tbl[i].col_type    = 'f';
  tbl[i].input_type  = "number";
  defList[tbl[i].column_name] = i;
  i++;
  tbl[i].column_name = "currency";
  tbl[i].post_code   = "curr";
  tbl[i].label       = "Currency";
  tbl[i].placeholder = "5000";
  tbl[i].col_type    = 's';
  tbl[i].input_type  = "dropDown";
  tbl[i].drop_down_table     = oConfig.tbl_prefix + "_currencies";
  tbl[i].drop_down_keyField  = "currency_id";
  tbl[i].drop_down_keyFieldQuote = "'";
  tbl[i].drop_down_showField = "currency_id";
  tbl[i].drop_down_default   = "EUR";
  defList[tbl[i].column_name] = i;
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
  defList[tbl[i].column_name] = i;

  tbl[1].set_value(0);  // to initialize the cash_flow_id to zero (avoid NULLs)
}
