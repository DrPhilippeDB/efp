/*
 *
 * class asset
 *
 * copyright: (c) Philippe De Brouwer 2015
 *
 * last modification: 2015-11-25
 *
 */

class asset: public bona
{
public:
  asset(); // the CONSTRUCTOR
};


/**********************************************
 * asset
 * CONSTRUCTOR
 * ********************************************/
asset::asset()
{
  int i;
  tbl_name = oConfig.tbl_prefix + "_assets";
  class_name = "asset";
  action_ref = "a";
  i=1;
  tbl[i].column_name = "asset_id";
  tbl[i].post_code   = "aid";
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
  tbl[i].placeholder = "describe the asset in your own words";
  tbl[i].col_type    = 's';
  tbl[i].input_type  = "text";
  defList[tbl[i].column_name] = i;
  i++;
  tbl[i].column_name = "asset_class";
  tbl[i].post_code   = "asc";
  tbl[i].label       = "Asset Class";
  tbl[i].placeholder = "";
  tbl[i].col_type    = 's';
  tbl[i].input_type  = "dropDown";
  tbl[i].drop_down_table     = oConfig.tbl_prefix + "_asset_classes";
  tbl[i].drop_down_keyField  = "asset_class_id";
  tbl[i].drop_down_keyFieldQuote = "'";
  tbl[i].drop_down_showField = "asset_class_name";
  tbl[i].drop_down_default   = "1";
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

  tbl[1].set_value(0);  // to initialize the asset_id to zero (avoid NULLs)
}
