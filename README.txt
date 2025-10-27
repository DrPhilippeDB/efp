~~~~~~~~~~~~ PERSONAL FINANCIAL PLANNER ~~~~~~~~~~~~

~~~~~~~~  (C) Philippe J.S. De Brouwer 2015 ~~~~~~~~



VERSION HISTORY
===============

V0.4.0  --- 2015-02-24
----------------------
- design: responsive design via Bootstrap (while original design remains an option)
- collapsible design for the "Personalize screen" (only for the responsive design)
- collapsible design for the "feedback screen" (only for the responsive design)
- collapsible design for the "Simulate screen" (only for the responsive design)
- improved presentation of the expected returns and volatilities
- added a configuration parameter that allows to present ER and vol separate or together in the "personalize" screen.
- solved a bug in the follow-up screen that prevented the simulation length to be adapted
- added login and register on the home-screen (one or two clicks less for the user)
- design: improved presentation of the follow-up screen in many aspects
- added: a dashboard for the follow up, it is not only the next logical step, but could be the prototype of a report to a customer

V0.3.0  --- 2015-02-12
----------------------
- created: more asset classes added (including their expected returns and varCov matrices)
- created: an algorithm that translates experience, knowledge and preference into limits for each asset class
- added: an interface to set MiFID inspired parameters such as experience and knowledge per asset class (including a new screen "Preferences")
- added: the functionality to limit portfolio selection to respect the above set limits
- added: configuaration options for the name of the software, database parameters, etc. at compilation level (ie. no user interface yet, but it is an improvement to maintain the software)
- solved bug: the investment goal's cash flows are not taken into account for the follow-up screen
- solved bug: segmentation fault because of the varCov matrix begin written outside its defined memory space
- create & develop: change tables so they accomodate a currency for E_R, sigma and model portfolios
- create & develop: add some psychological test for the asset allocation of the unallocated goal.
- design: improve the goal-input facility: make sure only the relevant fields are visible
- develop: add a user interface to change and/or review the the assumptions
- improved the feedback for the Follow Up --> the concept of "new color" introduced, to make clear that it is a dynamic target
- design: improved the presentation of the charts and their legends
- user friendlyness: more intuitive graphs for the "rainy day savigs", improved textual feedback that is more adapted to the situation

V0.2.0  --- 2015-09-20
----------------------
- created & developped: simulations, to show the user "what could happen"
- created & developped: reporting prototype ("follow up")
- created & developped: user interface to change basic settings for the user (name, first name, birth date, etc.)
- design: improved presentation and graphs


V0.1.0  --- 2015-03-15
----------------------
- basic functionality operational, all major screens to input goals, savings and holdings, feedback


FURTHER DEVELOPMENT PLANS
=========================
- create & develop: improve currency (optimize in function of each goal's currency) --> necessary to have E_R, sigma and model portfolios per currency :-/
- create & develop: create further optimization beyond the standard portfolios (hill climb algorithm)
- create & develop: change algoritm to optimize amount_asap goals
- create & develop: link to real investment products
- create & develop: interface to allow registration of Advisers (that hold a portfolio of Investors)

- develop: add a user interface to change and/or review the the assumptions per currency
- develop: add an interface to switch on or off further optimization than the model portfolios, presentation, etc.
- develop: make the langueage selectable at runtime + add a user interface to change the language

- design: improve presentation for the "unallocated goal"
- design: have a calendar-date input facility
- design: improve the goal-input facility: add [years from now] to [age] converting tool

- maintainance: make the class html_helper and db_helper a namespace
- maintainance: improve security and further hardening




APPENDIX 1: questions
=====================

2. What describes your goal with this tool best?
   a. I'm between 20 and 35 years old and want to safe only for some specific goals
   b. I want to safe for my retirement and other goals (typically between 30 and 60 years old)
   c. I'm very close to retiring
   d. I'm already retired
====> could impact the unallocated goal, but also other limits ...

3. If you would have savings left that are not to be used by your important life goals. What describes your approach best?
   a. I prefer safety above all. I don't care about gaining on those savings, it's only safety that counts.
   b. Safety is most important, but I would like some upside potential, at least something better than inflation.
   c. Safety is important, but I certainly seek moderate gains.
   d. I value capital gains more than safety.
   e. I'm only interested in the potential gains and are willing to take high risks on this portfolio.
====> question specific for the unallocated goal

