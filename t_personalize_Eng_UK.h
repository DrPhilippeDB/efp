//const string t_personalize1 = "<p>For Accurate advice, fill out this form very carefully.</p><p><b>NOTE</b>: make sure to save changes in each section before moving on to another section! Otherwise those changes will be lost!</p></p>";
const string t_personalize_concepts = "<h2>On Setting the Limits for Each Asset Class</h2> \
<p>Here you can use your past experience, knowledge and desirability to set limits for all asset classes. Please bear in mind that \
<ul><li>the sum of the weights should be at least 100% (best make sure that there is significantly more freedom),</li> \
<li>Also bear in mind that each limitation is moving your portoflio farther away from being optiomal: even if you don't like an asset class, it can be a very valuable diversification to your portoflio. Our system will only select asset classes if if they fit in the portfolio (reduce the risk of not reaching your goal).</li></ul> \
<p>You can use the following concepts to allow the system to suggest some limits:</p> \
<ul><li><b>experience:</b> assesses whether you have used these asset class in the past. If you used these asset class in your own portfolio, at work in your actual or previous job and especially if you used to trade frequently high volumes, you might rate yourself high on this.</li> \
<li><b>knowledge:</b> do you understand what these financial asset class do? Did they appear in your education (high school, university). Do you understand how they behave? Score yourself high if you know very well what these asset class do, how they behave and how they can be risky.</li> \
<li><b>desirability:</b> regardless of how much you know about this asset class, you might still not like them too much. Rate this low if you don't like the asset class</li> \
</ul> \
";
const string t_personalize_scoring = "<p>Use the folowing scale to rate your knowledge, experience and desirability of having an asset class in your portfolio</p> \
<ul><li><b>1</b>: none / not at all</li> \
<li><b>2</b>: a little</li> \
<li><b>3</b>: average</li> \
<li><b>4</b>: much</li> \
<li><b>5</b>: all / best / very good</li> \
</ul> \
";

const string t_Knowledge    = "knowledge";
const string t_Experience   = "Experience";
const string t_Desirability = "Desirability";
const string t_Max_Exp      = "Maximum Exposure";

const string t_info_curr    = "this is your base currency (all amounts in other currencies will be converted to this one (NOT ACTIVE YET!!)";
const string t_info_bdate   = "Your birthdate is necessary to allow you to enter a goal by only providing your age at which you want to attain this goal.";
const string t_info_simtill = "this is the age till which simulations will run. Be realistic here, sure one will want to become 200 years old, but it does not make sense to simulate too long in the future.";

//typedef unordered_map<string, string> stringMAP;
//unordered_map<string, stringMAP> t_personalize;
//std::map< std::string, std::map<std::string, std::string> > t_personalize;

const string t_reload      = "Reload Initial ";
unordered_map<string, unordered_map<string, string> > t_personalize;
void init_personalize()
{ // these initializations will only work within a function
  t_personalize["general"]["title"]   = "General Parameters";
  t_personalize["general"]["info"]    = "";
  t_personalize["general"]["content"] = "General Parameters"; 
  t_personalize["prefs"]["title"]     = "Rate On a Scale of 1 to 5";
  t_personalize["prefs"]["info"]      = "<p>Rate your experience, knowledge and how much you desire it for each asset class. Use a scale from 1 to 5 (eg. &quot;1&quot; its the choice if you have no experience, no knowledge and you do not want it. Five would be the choice if you know a lot about it, used it before and have no issues in owning it).</p><p>As you will see in the &quot;Maximum Exposure&quot; column, this information is used to set limits on the maximum exposure to each asset class individually.</p>";
  t_personalize["prefs"]["content"]   = "Preferences"; 
  t_personalize["ER"]["title"]        = "Your Expectations on Return";
  t_personalize["ER"]["info"]         = "<p>Your expectations for the returns to expect (in percentage per annum!)</p><p><b>NOTE</b>: these expectations are AFTER inflation (so if you expect cash to yield 2% and inflation to be 2%, then the expected return of cash is -1% (indeed negative)!</p>";
  t_personalize["ER"]["content"]      = "Expected Returns";
  t_personalize["ER"]["theader"]      = "Annual Expected Returns";
  t_personalize["vol"]["title"]       = "Your Expectations on Volatility";
  t_personalize["vol"]["info"]        = "<p>Your expectations for the volatilities to expect (in percentage per annum)</p><p><b>NOTE</b>: rounding errors might occur, because the software stores volatilities and correlations combined as a &quot;covariance matrix&quot;!</p>";
  t_personalize["vol"]["content"]     = "Expected volatilities";
  t_personalize["vol"]["theader"]     = "Expected volatilities";
  t_personalize["corr"]["title"]      = "Your Expectations on Correlations";
  t_personalize["corr"]["info"]       = "<p>Your expectations for the correlations to expect (in percentage and for annual returns)</p><p><b>NOTE</b>: rounding errors might occur, because the software stores volatilities and correlations combined as a &quot;covariance matrix&quot;!</p>";
  t_personalize["corr"]["content"]    = "Expected Correlations";
  t_personalize["ERvol"]["title"]     = "Your Expectations on Return and Volatility";
  t_personalize["ERvol"]["info"]      = t_personalize["ER"]["info"] + " " + t_personalize["vol"]["info"];
  t_personalize["ERvol"]["content"]   = "Expected Returns and volatilities";
}
