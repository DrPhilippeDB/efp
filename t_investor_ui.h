/**
 * t_investor_ui.h
 * 
 * contains definitions of text formats used in investor_ui.class.cpp
 */

/**
 * show_config_form_body
 */
const string t_iui_presstyle = "Presentation Style";
const string t_iui_content   = "Content";

const string t_iui_newasset1  = "New asset, &quot;";          //New asset, &quot;" + oAsset.tbl[2].get_sValue() + "&quot;, successfully added.
const string t_iui_newasset2  = "&quot;, successfully added."; //New asset, &quot;" + oAsset.tbl[2].get_sValue() + "&quot;, successfully added.
const string t_iui_assetchng1 = "Changes to asset, &quot;"; //Changes to asset, &quot;" + oAsset.tbl[3].get_sValue() + "&quot;, successfully saved.
const string t_iui_assetchng2 = "&quot;, successfully saved."; //Changes to asset, &quot;" + oAsset.tbl[3].get_sValue() + "&quot;, successfully saved.
const string t_iui_assetdel1  = "The asset #"; //asset #" + aid + "; successfully deleted.
const string t_iui_assetdel2  = " was deleted"; //asset #" + aid + "; successfully deleted.

const string t_iui_goalnew1   = "New goal, &quot;";//" + oGoal.tbl[2].get_sValue() + "&quot;, successfully added.
const string t_iui_goalnew2   = "&quot; was created.";//" + oGoal.tbl[2].get_sValue() + "&quot;, successfully added.
const string t_iui_goalsave1  = "Changes to goal, &quot;"; //Changes to goal, &quot;" + oGoal.tbl[3].get_sValue() + "&quot;, successfully saved.
const string t_iui_goalsave2  = "&quot; are saved."; //Changes to goal, &quot;" + oGoal.tbl[3].get_sValue() + "&quot;, successfully saved.
const string t_iui_goaldel1   = "Goal #"; //Goal #" << gid << "; successfully deleted.
const string t_iui_goaldel2   = " was deleted."; //Goal #" << gid << "; successfully deleted.
const string t_iui_cfadd1     = "The new cash flow (future saving) &quot;";//New cash flow, &quot;" + oCF.tbl[2].get_sValue() + "&quot;, successfully added.
const string t_iui_cfadd2     = "&quot; was added.";//New cash flow, &quot;" + oCF.tbl[2].get_sValue() + "&quot;, successfully added.
const string t_iui_cfsave1    = "Changes to cash flow &quot;"; // Changes to cash flow, \"" + oCF.tbl[3].get_sValue() + "\", successfully saved.
const string t_iui_cfsave2    = "&quot; are saved."; // Changes to cash flow, \"" + oCF.tbl[3].get_sValue() + "\", successfully saved.
const string t_iui_cfdel1     = "The saving (cash flow) &quot;"; //CF #" + cid + "; successfully deleted.
const string t_iui_cfdel2     = "&quot; was deleted."; //CF #" + cid + "; successfully deleted.


//parse_goal_box
const string t_iui_goalpast   = "This goal seems to be in the past ... please check.";
const string t_iui_benchmark  = "benchmark";
const string t_iui_savingplan = "savings plan";
const string t_iui_plot       = "overview plot";
const string t_iui_remarks    = "remarks";

//show_simulation
const string t_iui_sim1       = "<p>You stated "; //number of goals
const string t_iui_sim2       = " goals, below you will find one scenario of what might happen.";
const string t_iui_simulated  = "simulated evolution";

const string t_iui_simul_note  = "This is only <b>one</b> possible outcome, press [enter], [F5] or the refresh button to see another possible simulation (eventually change the simulation horizon).<br>Note that future results not only depend on how exact you follow the savings-plan (amounts and benchmark), but also on the specific market evolution!";

//show_followup
const string t_iui_followup1  = "This page presents <strong>a simulation</strong> of what can possible happen in the future. In other words it is a simulation of how a dashboard to follow up on investments could look like in the future (given a certain market evolution). So, in an operational version of this software you would not have to put in a number of months to simulate, the system would rather drop you an emeail with this overview updated with today's market values.</p><p>Last session You stated "; // numbergoals
const string t_iui_followup2  = " goals. Below you find more information on any recommended actions.";
const string t_iui_followupgoals = "The results per investment goal";
const string t_iui_maylook    = "How it might looks like in "; //years
const string t_iui_rainyday   = "Since this is your &quot;buffer&quot; investment the main goal is to have a certain amount always available (so there is no specific goal at a specific time).";
const string t_iui_newcolor   = "The new color of this goal is";
const string t_iui_after      = "This means that -if you have carefully followed the investment plan and the scenario was as described above- after";
const string t_iui_newadvice  = "the new advice at that moment would be:";

//show_goal_help_form_body
const string t_iui_g_title   = "Goal Definition Screen";
const string t_iui_g_warning = "All the goals that are filled out on this screen will be added to your financial plan (on top of the existing ones)";
const string t_iui_g_goals   = "Here are some common goals that might help you to set your goals";
const string t_iui_g_save_er = "The from-date for the retirement income was in the past. So, this has been changed to today's date";
const string t_iui_g_ret_title   = "Retirement";
const string t_iui_g_ret_desc    = "<p>Retirement is one of the most important goals to save for.<br/>"
   "In order to plan for your retirement, you will need to do the following steps:<ul>"
      "<li>find out how much retirement income you will get from any sources outside this plan (minimal income, legal retirment, etc.)</li>"
      "<li>find out how much monthly expenses you will have (housing, housing related costs, food, clothes, presents, etc.)</li>"
      "<li>make the difference of the two above: that difference is the amount that you will need every month. Fill it in below.</li></ul></p>";
const string t_iui_g_ret_agefrom = "needed from";
const string t_iui_g_ret_agefromX= "&nbsp; years old";
const string t_iui_g_ret_agetill = "till";
const string t_iui_g_ret_agetillX= "&nbsp; years old";
const string t_iui_g_ret_income  = "extra monthly income of";
const string t_iui_g_rainyd_title= "Rainy Day Savings";
const string t_iui_g_rainyd_desc = "<p>A second investment goal that might come to your attention is \"a saving for the rainy day\". It is an amount that you will always want to keep available in case something unforeseen happens. Some of the reasons why you would need this are those that you did do not plan for (as separate goals). Examples are urgent repair on the house, legal assistance, repatriation, hospitalisation costs (not covered by any insurance or the amount that you might have to advance), etc.</p>"
   "<p>Troubles to decide on the amount? Try on of the following rule of thumb: two monthly salaries plus two months rent (or equivalent rental potential if you live in your own place)</p>";
const string t_iui_g_rainyd_amount = "amount of rainy day savings";
const string t_iui_g_ins_title     = "Insurances";
const string t_iui_g_ins_desc      = "<p>While it is probably easier to keep insurances out of this analysis (ie. deduce insurance payments that you plan to add from your saving capacity), it is very important to consider if you would need any of the following insurances and make sure that you have them in place!</p>"
    "<ul>"
      "<li>life insurance: provides a certain amount of money for your close ones in case you pass away, not only to cover cost related to that unfortunate moment, but also to make sure they can live the life you want them to live without your contribution.</li><li>hospitalisation insurance: pays (preferably as third payer) for the event of hospitalisation</li>"
      "<li>income insurance: in case you lose your income due to loss of business or loss of ability to work, you might want to have some replacement income in place.</li>"
      "<li>insurance on any important properties: use as a rule of thumb that any utilitaraian object that you can not easily by back should be insured (eg. if you loose your computer it might be no problem to replace it but if your house burns down you might not be able to recover from that: so you need an insurance on the house!</li>"
      "<li>TPL for your and those people for whome you're legally responsible</li><li>Any relevant professional insurance (eg. you might be legally responsible for the advice that you give as consultant)</li>"
    "</ul>";
const string t_iui_g_child_title  = "Savings for (Grand-) Children";
const string t_iui_g_child_desc   = "<p>Set aside some money for your loved ones, such as children and grand-children. Most probably you will want to save for their studies or provide them with a certain amount of money \"to start their lives\"</p>";
const string t_iui_g_child1_title = "Child 1";
const string t_iui_g_child2_title = "Child 2";
const string t_iui_g_child3_title = "Child 3";
const string t_iui_g_child_name   = "name (description)";
const string t_iui_g_fexp_title   = "Foreseeable expenses";
const string t_iui_g_amount       = "amount";
const string t_iui_g_descr        = "description";
const string t_iui_g_due_in       = "due in";
const string t_iui_g_fex_title    = "Foreseeable Exenses";
const string t_iui_g_fex_desc     = "Examples are:"
  "<ul><li>repair to your dwelling house</li>"
  "<li>a new car</li>"
  "<li>etc.</li></ul>";
const string t_iui_g_fex_age      = "age to realize this dream";
const string t_iui_g_add          = "ADD all goals that are filled out";

const string t_iui_hidesavings    = "Hide Savings Plan";
const string t_iui_totportf       = "Total Portfolio";
const string t_iui_totportf_desc  = "<p>While all goals can be managed in separate portfolios, it might as well suit you to keep all your assets in one portfolio. If you choose to do so, it should look more or less as follows.<br>Below we show the content of your ideal portfolio on different short time horizons. This should allow you to decide on what benchmark you need for the next year.</p>"
  "<p>On longer horizons, we recommended to re-run and update this tool in the future (eg. once per year) and adapt your portfolio accordingly.</p>\n";

//show_benchmark
const string t_iui_bm_title = "Composition in Asset Classes";

//implementation
//const string t_iui_imp_t1job     = "0. How to Proceed";
const string t_iui_imp_t2portf   = "Restructuring your actual portfolio";
const string t_iui_imp_t21simple = "A Simple Solution";
const string t_iui_imp_t22getit  = "How to obtain this portrfolio";
const string t_iui_imp_t221precise="Precise plan";
const string t_iui_imp_t222mintr = "Strategy with minimal transactions";
const string t_iui_imp_t3savings = "Your Savings Plan";

const string t_iui_imp_jobathand = "<p>Now, there are two important things to do:<ol><li>you need to restructure your investment portfolio to match the desired structure and </li><li>make sure to follow the saving-plans</li></ol></p>";
const string t_iui_imp_stdgoals  = "The most simple solution is to invest in standard portfolios that will provide your per goal the risk profile that is needed. So, this is what your portfolio should look like.";



