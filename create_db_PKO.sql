-- --------------------------------------
-- create user efp
-- -------------------------------------
CREATE DATABASE efp;
-- GRANT SELECT, INSERT, UPDATE, DELETE ON efp.* TO efp@localhost;
GRANT ALL PRIVILEGES ON efp.* To 'efp'@'localhost' IDENTIFIED BY 'efp.cger';

USE efp;

-- ----------------------------------------------------------------------------
-- pko1_investors
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_investors`;
CREATE TABLE `pko1_investors`
  (
  investor_id       INT(10) unsigned auto_increment PRIMARY KEY not null,
  user_name         VARCHAR(50) NOT NULL,
  first_name        VARCHAR(100),
  last_name         VARCHAR(100),
  password          VARBINARY(100) NOT NULL,
  currency          CHAR(3) NOT NULL DEFAULT "PLN",
  birth_date        DATE NOT NULL,
  simulate_till_age INT(10) NOT NULL DEFAULT 90,
  active_actions    VARCHAR(10),
  created_at        TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  last_login_at     TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  last_activity_at  TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  is_logged_in      INT(1) DEFAULT 1,
  c_layout           CHAR(1) DEFAULT "2",         -- the prefered layout   (2 = Bootstrap)
  c_language         CHAR(1) DEFAULT "1",         -- the prefered language (1 = English)
  c_show_aside       CHAR(1) DEFAULT "1",         -- show/hide the aside hints (1 = true, 0 = false)
  c_font_combination CHAR(1) DEFAULT "5",         -- index of font combination
  c_show_social      CHAR(1) DEFAULT "0",         -- show/hide the links for social media (1 = true, 0 = false)
  c_merge_ER_vol     CHAR(1) DEFAULT "1",         -- merge ER and vol tables in Personalize (1 = true, 0 = false)
  c_simul_show_table CHAR(1) DEFAULT "0",         -- show table with simulation parameters in Simulate (1 = true, 0 = false)
  c_impl_nbr_months  INT(10) NOT NULL DEFAULT 12, -- the number of months that the savings plan has to be shown in the implementation screen
  c_risk_function    VARCHAR(10) DEFAULT "VaR"
  ) ENGINE INNODB COLLATE 'utf8_general_ci';

CREATE UNIQUE INDEX idx_user_name ON pko1_investors (user_name);

insert into pko1_investors (user_name, first_name, last_name, password, currency,birth_date)  value ('phdb@hotmail.com', 'Philippe', 'De Brouwer', AES_ENCRYPT('salt',CONCAT('salt','k35f9vfgDtjTe1')), 'PLN','1969-02-21');
insert into pko1_investors (user_name, first_name, last_name, password, currency,birth_date)  value ('hans@hotmail.com', 'Hans', 'Van de Herreweghe', AES_ENCRYPT('salt',CONCAT('salt','k35f9vfgDtjTe1')), 'PLN','1949-02-21');

-- prune query
UPDATE pko1_investors SET is_logged_in = 0 WHERE TIMESTAMPDIFF(MINUTE, last_activity_at, CURRENT_TIMESTAMP()) > 30;

select * from pko1_investors;

SELECT first_name, user_name, AES_DECRYPT(password, concat('salt','k35f9vfgDtjTe1')) from pko1_investors;

-- ----------------------------------------------------------------------------
-- pko1_currencies
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_currencies`;
CREATE TABLE `pko1_currencies`
  (
  currency_name  VARCHAR(100) NOT NULL,
  currency_id    CHAR(3) PRIMARY KEY,
  eur_p_one      REAL,
  one_p_eur      REAL,
  is_base_curr   BOOLEAN DEFAULT FALSE
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

/*LOAD DATA INFILE '/db/currencies.csv' INTO TABLE `pko1_currencies`
  FIELDS TERMINATED BY ';'
  ENCLOSED BY '"'
  LINES TERMINATED BY '\n'
  IGNORE 1 LINES
  ;
  */
 -- eg. from : http://www.oanda.com/currency/table
 
/* the new standard is secure-file-priv, so
1. find the path from which mysql can upload:
SHOW VARIABLES LIKE "secure_file_priv";
2. then move the data there
*/
LOAD DATA INFILE '/var/lib/mysql-files/x_rates.csv' INTO TABLE `pko1_currencies`
  FIELDS TERMINATED BY ','
  ENCLOSED BY '"'
  LINES TERMINATED BY '\n'
  IGNORE 1 LINES
  ;
  
UPDATE `pko1_currencies` SET is_base_curr = TRUE WHERE currency_id = "PLN";
    
  
-- ----------------------------------------------------------------------------
-- pko1_preferences
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_preferences`;
CREATE TABLE `pko1_preferences`
  (
  investor     INT(10) REFERENCES pko1_investors(investor_id) ON DELETE CASCADE,
  asset_class  INT(10) NOT NULL REFERENCES pko1_asset_classes(asset_class_id) ON DELETE RESTRICT,
  experience   INT(1)  NOT NULL DEFAULT 3,
  knowledge    INT(1)  NOT NULL DEFAULT 3,
  desirability INT(1)  NOT NULL DEFAULT 3,
  max_exposure REAL    NOT NULL DEFAULT 3
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

  
-- ----------------------------------------------------------------------------
-- pko1_assets
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_assets`;
CREATE TABLE `pko1_assets`
  (
  asset_id    INT(10) unsigned auto_increment PRIMARY KEY not null,
  investor    INT(10) REFERENCES pko1_investors(investor_id) ON DELETE CASCADE,
  asset_class INT(10) NOT NULL REFERENCES pko1_asset_classes(asset_class_id) ON DELETE RESTRICT,
  description VARCHAR(50) NOT NULL,
  currency    CHAR(3) NOT NULL REFERENCES pko1_currencies(currency_id) ON DELETE RESTRICT,
  amount      DECIMAL(12,2)
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

-- ----------------------------------------------------------------------------
-- pko1_asset_classes
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_asset_classes`;
CREATE TABLE `pko1_asset_classes`
  (
  asset_class_id    INT(10) unsigned auto_increment PRIMARY KEY not null,
  asset_class_name  VARCHAR(50) NOT NULL,
  E_R               REAL,
  pdf               INT(10)  -- ref to table with distributions
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pko1_asset_classes (asset_class_id, asset_class_name, E_R) VALUES
  (1,	"Cash PLN",	    0.005),
  (2,	"Bonds PLN",	0.033),
  (3,	"Bonds USD",	0.050),
  (4,	"Bonds JPY",	0.052),
  (5,	"Equity PL",	0.080),
  (6,	"Equity USA",	0.090),
  (7,	"Equity EM",	0.100),
  (8,	"Gold",	        0.060),
  (9,	"Hedge Funds",	0.060),
  (10,	"Real Estate",	0.040);


-- update pko1_asset_classes SET E_R = 0.005 where asset_class_id = 1;


-- ----------------------------------------------------------------------------
-- pko1_ER_personal
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_ER_person`;
CREATE TABLE `pko1_ER_person`
  (
  asset_class   INT(10) unsigned not null
                REFERENCES pko1_asset_classes(asset_class_id) ON DELETE CASCADE,
  E_R           REAL,
  person        INT(10), -- REFERENCES pko1_investors(investor_id) ON DELETE CASCADE,
  person_type   CHAR(1) -- i = investor, a = advisor, b = bank
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';
-- NOTE: the user in this table will have to be cleaned up manually (as the cascade on delete cannot work)
  
-- ----------------------------------------------------------------------------
-- pko1_covar
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_covar`;
CREATE TABLE `pko1_covar`
  (
  asset_class_i    INT(10) unsigned not null
                   REFERENCES pko1_asset_classes(asset_class_id) ON DELETE CASCADE,
  asset_class_j    INT(10) unsigned not null
                   REFERENCES pko1_asset_classes(asset_class_id) ON DELETE CASCADE,
  covar          REAL not null,
  PRIMARY KEY (asset_class_i, asset_class_j)
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pko1_covar (asset_class_i, asset_class_j, covar) VALUES (1, 1, 2E-04), (1, 2, 0), (1, 3, 3E-04), (1, 4, 1E-04), (1, 5, -4E-04), (1, 6, -4E-04), (1, 7, -1.6E-03), (1, 8, -7E-04), (1, 9, 1E-04), (1, 10, -6E-04), (2, 1, 0), (2, 2, 2.8E-03), (2, 3, 2.4E-03), (2, 4, 3E-04), (2, 5, -1.1E-03), (2, 6, 6E-04), (2, 7, -8.7E-03), (2, 8, -1.4E-03), (2, 9, -1E-04), (2, 10, 1.2E-03), (3, 1, 3E-04), (3, 2, 2.4E-03), (3, 3, 1.35E-02), (3, 4, 9.1E-03), (3, 5, 0), (3, 6, 6.4E-03), (3, 7, -4.6E-03), (3, 8, 4.8E-03), (3, 9, 1.03E-02), (3, 10, -3.1E-03), (4, 1, 1E-04), (4, 2, 3E-04), (4, 3, 9.1E-03), (4, 4, 1.92E-02), (4, 5, -3.9E-03), (4, 6, 1.9E-03), (4, 7, 2.1E-03), (4, 8, 8.8E-03), (4, 9, 5.5E-03), (4, 10, -6.2E-03), (5, 1, -4E-04), (5, 2, -1.1E-03), (5, 3, 0), (5, 4, -3.9E-03), (5, 5, 4.48E-02), (5, 6, 4.11E-02), (5, 7, 4.71E-02), (5, 8, -1E-03), (5, 9, 2.47E-02), (5, 10, 1.15E-02), (6, 1, -4E-04), (6, 2, 6E-04), (6, 3, 6.4E-03), (6, 4, 1.9E-03), (6, 5, 4.11E-02), (6, 6, 5E-02), (6, 7, 3.59E-02), (6, 8, -2.7E-03), (6, 9, 2.82E-02), (6, 10, 8.4E-03), (7, 1, -1.6E-03), (7, 2, -8.7E-03), (7, 3, -4.6E-03), (7, 4, 2.1E-03), (7, 5, 4.71E-02), (7, 6, 3.59E-02), (7, 7, 0.1141), (7, 8, 2.64E-02), (7, 9, 3.27E-02), (7, 10, 8.1E-03), (8, 1, -7E-04), (8, 2, -1.4E-03), (8, 3, 4.8E-03), (8, 4, 8.8E-03), (8, 5, -1E-03), (8, 6, -2.7E-03), (8, 7, 2.64E-02), (8, 8, 2.43E-02), (8, 9, 4.7E-03), (8, 10, -7E-04), (9, 1, 1E-04), (9, 2, -1E-04), (9, 3, 1.03E-02), (9, 4, 5.5E-03), (9, 5, 2.47E-02), (9, 6, 2.82E-02), (9, 7, 3.27E-02), (9, 8, 4.7E-03), (9, 9, 2.63E-02), (9, 10, 1.4E-03), (10, 1, -6E-04), (10, 2, 1.2E-03), (10, 3, -3.1E-03), (10, 4, -6.2E-03), (10, 5, 1.15E-02), (10, 6, 8.4E-03), (10, 7, 8.1E-03), (10, 8, -7E-04), (10, 9, 1.4E-03), (10, 10, 1.24E-02);


-- ----------------------------------------------------------------------------
-- pko1_covar_personal
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_covar_person`;
CREATE TABLE `pko1_covar_person`
  (
  asset_class_i   INT(10) unsigned not null
                  REFERENCES pko1_asset_classes(asset_class_id) ON DELETE CASCADE,
  asset_class_j   INT(10) unsigned not null
                  REFERENCES pko1_asset_classes(asset_class_id) ON DELETE CASCADE,
  covar           REAL,
  person          INT(10), -- REFERENCES pko1_investors(investor_id) ON DELETE CASCADE,
  person_type     CHAR(1) -- i = investor, a = advisor, b = bank
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';
-- NOTE: the user in this table will have to be cleaned up manually (as the cascade on delete cannot work)
  
  
-- ----------------------------------------------------------------------------
-- pko1_frequencies
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_frequencies`;
CREATE TABLE `pko1_frequencies`
  (
  frequency_id    CHAR(1) PRIMARY KEY not null,
  frequency_name  VARCHAR(50) NOT NULL
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pko1_frequencies (frequency_id, frequency_name) VALUES ("M", "Monthly"), ("Q", "Quarterly"), ("S", "Semi-annual"), ("A", "Annual"), ("O", "Once");

-- ----------------------------------------------------------------------------
-- pko1_cash_flows
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_cash_flows`;
CREATE TABLE `pko1_cash_flows`
  (
  cash_flow_id  INT(10) unsigned auto_increment PRIMARY KEY not null,
  investor      INT(10) REFERENCES pko1_investors(investor_id) ON DELETE CASCADE,
  description   VARCHAR(50) NOT NULL,
  amount        DECIMAL(12,2),
  currency      CHAR(3) NOT NULL REFERENCES pko1_currencies(currency_id) ON DELETE RESTRICT,
  from_date     DATE NOT NULL,
  till_date     DATE NOT NULL,
  frequency     CHAR(1) REFERENCES pko1_frequencies(frequency_id) ON DELETE RESTRICT
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';


-- ----------------------------------------------------------------------------
-- pko1_need_levels
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_need_levels`;
CREATE TABLE `pko1_need_levels`
  (
  need_level_id  INT(10) unsigned PRIMARY KEY not null,
  description VARCHAR(50) NOT NULL
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pko1_need_levels (need_level_id, description) VALUES (1, "Physiological"), (2, "Security"), (3, "Love/belonging"), (4, "Esteem"), (5, "Self Actualization");

-- ----------------------------------------------------------------------------
-- pko1_goal_types
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_goal_types`;
CREATE TABLE `pko1_goal_types`
  (
  goal_type_id  INT(10) unsigned PRIMARY KEY not null,
  description VARCHAR(50) NOT NULL
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pko1_goal_types (goal_type_id, description) VALUES (0, "unallocated"), (1, "amount@date"), (2, "income from/to"), (3, "rainy day savings"), (4, "amount asap");


-- ----------------------------------------------------------------------------
-- pko1_goals
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_goals`;
CREATE TABLE `pko1_goals`
  (
  goal_id          INT(10) unsigned auto_increment PRIMARY KEY not null,
  investor         INT(10) REFERENCES pko1_investors(investor_id) ON DELETE CASCADE,
  goal_type        INT(10) REFERENCES pko1_goal_types(goal_type_id) ON DELETE CASCADE,
  description      VARCHAR(50) NOT NULL,
  need_level       INT(10) REFERENCES pko1_need_levels(need_level_id) ON DELETE RESTRICT,
  realization_age  REAL,
  from_date        DATE DEFAULT NULL,
  till_date        DATE DEFAULT NULL,
  frequency        CHAR(1) REFERENCES pko1_frequencies(frequency_id) ON DELETE RESTRICT,
  amount           DECIMAL(12,2) not null,
  currency         CHAR(3) NOT NULL REFERENCES pko1_currencies(currency_id) ON DELETE RESTRICT,
  max_shortfall    DECIMAL(12,2) not null DEFAULT 0,
  priority         INT(10)
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';
  

*/
-- ----------------------------------------------------------------------------
-- pko1_portfolios
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_portfolios`;
DROP TABLE IF EXISTS `pko1_portfolios`;
CREATE TABLE `pko1_portfolios`
  (
  portfolio_id INT(10) unsigned PRIMARY KEY not null,
  description VARCHAR(50) NOT NULL
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pko1_portfolios (portfolio_id, description) VALUES (1, 'PKO Bursztynowy'), (2, 'PKO Szafirowy'), (3, 'PKO Rubinowy'), (4, 'PKO Szmaragdowy'), (5, 'PKo Diamentowy'), (6, 'PKO Obligacji Skarbowych'), (7, 'PKO Papierów Dłużnych'), (8, 'PKO Papierów Dłużnych USD'), (9, 'PKO Obligacji Długoterminowych'), (10, 'PKO Stabilnego Wzrostu'), (11, 'PKO Zrównoważony'), (12, 'PKO Akcji Plus'), (13, 'PKO Akcji Nowa Europa'), (14, 'PKO Akcji Rynku Polskiego'), (15, 'PKO Akcji Rynku Złota');

-- ----------------------------------------------------------------------------
-- pko1_portfolios_asset_classes
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pko1_portfolio_compositions`;
CREATE TABLE `pko1_portfolio_compositions`
  (
  portfolio   int(10) REFERENCES pko1_portfolios ON DELETE CASCADE,
  asset_class INT(10) REFERENCES pko1_asset_classes ON DELETE RESTRICT,
  percentage DECIMAL(5,2),
  PRIMARY KEY (portfolio, asset_class)
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

-- the Stones funds
INSERT INTO pko1_portfolio_compositions VALUES (1,1,0.35), (1,2,0.6), (1,5,0.05), (2,1,0.30), (2,2,0.45), (2,5,0.20), (2,9,0.05), (3,1,0.2), (3,2,0.4), (3,5,0.3),(3,9,0.10), (4,1,0.15), (4,2,0.20), (4,5,0.55), (4,9,0.10), (5,2,0.05), (5, 5, 0.80), (5,9,0.15);
-- the core funds
INSERT INTO pko1_portfolio_compositions VALUES (6,1,0.20), (6,2,0.75),(6,9,0.05), (7,1,0.2), (7,2,0.8), (8,1,0.3), (8,3,0.7),(9,1,0.05), (9,2, 0.95), (10,1,0.25),(10,2,0.6), (10,5,0.15), (11, 1, 0.2), (11,2,0.50), (11,5,0.30), (12,1,0.1), (12, 2, 0.15), (12,5,0.7), (12,10,0.05), (13,1,0.4), (13,5,0.1), (13,6,0.3), (13,7,0.2), (14,5, 1.0), (15,6,0.2), (15,8,0.8), (16,1,0.4), (16,6,0.6);

-- test:
select portfolio, sum(percentage) from pko1_portfolio_compositions GROUP BY PORTFOLIO;



-- insert into pko1_investors (select * from tbl_investors);
-- insert into pko1_goals (select * from tbl_goals);
-- insert into pko1_cash_flows (select * from tbl_cash_flows);
-- insert into pko1_preferences (select * from tbl_preferences);
