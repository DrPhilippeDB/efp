/**
 *
 * class solution
 *
 * copyright: (c) Philippe De Brouwer 2017
 *
 * created: 2017-002-06
 * last modification: 2017-02-06
 * 
 * This class holds a solution to an investment problem:
 *    1. per goal
 * 	1.1 the number of the optimal portfolio
 * 	1.2 the savings plan
 *    2. transaction plan (how to go from current assets to the desired portfolio)
 *
 */

class solution : public investor, public portfolio
{
public:
//inherited:  int investor_id;
  solution(int investor);       ///< Constructor
  std::map<int, int, float> saving_plan;           ///< saving_plan [goal, month, amount]
  std::map<int, int>      optimal_portf;           ///< optimal_portf [goal, portfolio_number]
  std::map<int, float, string> transaction_plan;   ///< transaction_plan[ordening number, amount, description]
  
  bool save();
  bool load(int investor);
 
//protected:
//  std::map<int, portfolio> portfolios;    ///< the standard portfolios, each with a number and a portfolio objects
// 
//private:

};

/**
* CONSTRUCTOR : investment_problem
*/
investment_problem::solution(int investor)
{
}