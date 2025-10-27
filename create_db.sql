-- --------------------------------------
-- create user efp
-- -------------------------------------
CREATE DATABASE efp;
-- GRANT SELECT, INSERT, UPDATE, DELETE ON efp.* TO efp@localhost;
GRANT ALL PRIVILEGES ON efp.* To 'efp'@'localhost' IDENTIFIED BY 'efp.cger';

USE efp;

-- ----------------------------------------------------------------------------
-- pfp4_investors
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_investors`;
CREATE TABLE `pfp4_investors`
  (
  investor_id       INT(10) unsigned auto_increment PRIMARY KEY not null,
  user_name         VARCHAR(50) NOT NULL,
  first_name        VARCHAR(100),
  last_name         VARCHAR(100),
  password          VARBINARY(100) NOT NULL,
  currency          CHAR(3) NOT NULL DEFAULT "EUR",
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

CREATE UNIQUE INDEX idx_user_name ON pfp4_investors (user_name);

insert into pfp4_investors (user_name, first_name, last_name, password, currency,birth_date)  value ('phdb@hotmail.com', 'Philippe', 'De Brouwer', AES_ENCRYPT('salt',CONCAT('salt','k35f9vfgDtjTe1')), 'EUR','1969-02-21');
insert into pfp4_investors (user_name, first_name, last_name, password, currency,birth_date)  value ('hans@mail.com', 'Hans', 'Van de Herreweghe', AES_ENCRYPT('cat',CONCAT('cat','k35f9vfgDtjTe1')), 'EUR','1949-02-21');

-- prune query
UPDATE pfp4_investors SET is_logged_in = 0 WHERE TIMESTAMPDIFF(MINUTE, last_activity_at, CURRENT_TIMESTAMP()) > 30;

select * from pfp4_investors;

SELECT *, AES_DECRYPT(password, concat('salt','k35f9vfgDtjTe1')) from pfp4_investors;

-- ----------------------------------------------------------------------------
-- pfp4_currencies
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_currencies`;
CREATE TABLE `pfp4_currencies`
  (
  currency_name  VARCHAR(100) NOT NULL,
  currency_id    CHAR(3) PRIMARY KEY,
  eur_p_one      REAL,
  one_p_eur      REAL,
  is_base_curr   BOOLEAN DEFAULT FALSE
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

/*LOAD DATA INFILE '/db/currencies.csv' INTO TABLE `pfp4_currencies`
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
LOAD DATA INFILE '/var/lib/mysql-files/x_rates.csv' INTO TABLE `pfp4_currencies`
  FIELDS TERMINATED BY ','
  ENCLOSED BY '"'
  LINES TERMINATED BY '\n'
  IGNORE 1 LINES
  ;
  
UPDATE `pfp4_currencies` SET is_base_curr = TRUE WHERE currency_id = "EUR";
    
  
-- ----------------------------------------------------------------------------
-- pfp4_preferences
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_preferences`;
CREATE TABLE `pfp4_preferences`
  (
  investor     INT(10) REFERENCES pfp4_investors(investor_id) ON DELETE CASCADE,
  asset_class  INT(10) NOT NULL REFERENCES pfp4_asset_classes(asset_class_id) ON DELETE RESTRICT,
  experience   INT(1)  NOT NULL DEFAULT 3,
  knowledge    INT(1)  NOT NULL DEFAULT 3,
  desirability INT(1)  NOT NULL DEFAULT 3,
  max_exposure REAL    NOT NULL DEFAULT 3
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

  
-- ----------------------------------------------------------------------------
-- pfp4_assets
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_assets`;
CREATE TABLE `pfp4_assets`
  (
  asset_id    INT(10) unsigned auto_increment PRIMARY KEY not null,
  investor    INT(10) REFERENCES pfp4_investors(investor_id) ON DELETE CASCADE,
  asset_class INT(10) NOT NULL REFERENCES pfp4_asset_classes(asset_class_id) ON DELETE RESTRICT,
  description VARCHAR(50) NOT NULL,
  currency    CHAR(3) NOT NULL REFERENCES pfp4_currencies(currency_id) ON DELETE RESTRICT,
  amount      DECIMAL(12,2)
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

-- ----------------------------------------------------------------------------
-- pfp4_asset_classes
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_asset_classes`;
CREATE TABLE `pfp4_asset_classes`
  (
  asset_class_id    INT(10) unsigned auto_increment PRIMARY KEY not null,
  asset_class_name  VARCHAR(50) NOT NULL,
  E_R               REAL,
  pdf               INT(10)  -- ref to table with distributions
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pfp4_asset_classes (asset_class_id, asset_class_name, E_R) VALUES
  (1,	"Cash EUR",	0.005),
  (2,	"Bonds EUR",	0.033),
  (3,	"Bonds USD",	0.050),
  (4,	"Bonds JPY",	0.052),
  (5,	"Equity EU",	0.080),
  (6,	"Equity USA",	0.090),
  (7,	"Equity EM",	0.100),
  (8,	"Gold",	        0.060),
  (9,	"Hedge Funds",	0.060),
  (10,	"Real Estate",	0.040);


-- update pfp4_asset_classes SET E_R = 0.005 where asset_class_id = 1;


-- ----------------------------------------------------------------------------
-- pfp4_ER_personal
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_ER_person`;
CREATE TABLE `pfp4_ER_person`
  (
  asset_class   INT(10) unsigned not null
                REFERENCES pfp4_asset_classes(asset_class_id) ON DELETE CASCADE,
  E_R           REAL,
  person        INT(10), -- REFERENCES pfp4_investors(investor_id) ON DELETE CASCADE,
  person_type   CHAR(1) -- i = investor, a = advisor, b = bank
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';
-- NOTE: the user in this table will have to be cleaned up manually (as the cascade on delete cannot work)
  
-- ----------------------------------------------------------------------------
-- pfp4_covar
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_covar`;
CREATE TABLE `pfp4_covar`
  (
  asset_class_i    INT(10) unsigned not null
                   REFERENCES pfp4_asset_classes(asset_class_id) ON DELETE CASCADE,
  asset_class_j    INT(10) unsigned not null
                   REFERENCES pfp4_asset_classes(asset_class_id) ON DELETE CASCADE,
  covar          REAL not null,
  PRIMARY KEY (asset_class_i, asset_class_j)
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pfp4_covar (asset_class_i, asset_class_j, covar) VALUES (1, 1, 2E-04), (1, 2, 0), (1, 3, 3E-04), (1, 4, 1E-04), (1, 5, -4E-04), (1, 6, -4E-04), (1, 7, -1.6E-03), (1, 8, -7E-04), (1, 9, 1E-04), (1, 10, -6E-04), (2, 1, 0), (2, 2, 2.8E-03), (2, 3, 2.4E-03), (2, 4, 3E-04), (2, 5, -1.1E-03), (2, 6, 6E-04), (2, 7, -8.7E-03), (2, 8, -1.4E-03), (2, 9, -1E-04), (2, 10, 1.2E-03), (3, 1, 3E-04), (3, 2, 2.4E-03), (3, 3, 1.35E-02), (3, 4, 9.1E-03), (3, 5, 0), (3, 6, 6.4E-03), (3, 7, -4.6E-03), (3, 8, 4.8E-03), (3, 9, 1.03E-02), (3, 10, -3.1E-03), (4, 1, 1E-04), (4, 2, 3E-04), (4, 3, 9.1E-03), (4, 4, 1.92E-02), (4, 5, -3.9E-03), (4, 6, 1.9E-03), (4, 7, 2.1E-03), (4, 8, 8.8E-03), (4, 9, 5.5E-03), (4, 10, -6.2E-03), (5, 1, -4E-04), (5, 2, -1.1E-03), (5, 3, 0), (5, 4, -3.9E-03), (5, 5, 4.48E-02), (5, 6, 4.11E-02), (5, 7, 4.71E-02), (5, 8, -1E-03), (5, 9, 2.47E-02), (5, 10, 1.15E-02), (6, 1, -4E-04), (6, 2, 6E-04), (6, 3, 6.4E-03), (6, 4, 1.9E-03), (6, 5, 4.11E-02), (6, 6, 5E-02), (6, 7, 3.59E-02), (6, 8, -2.7E-03), (6, 9, 2.82E-02), (6, 10, 8.4E-03), (7, 1, -1.6E-03), (7, 2, -8.7E-03), (7, 3, -4.6E-03), (7, 4, 2.1E-03), (7, 5, 4.71E-02), (7, 6, 3.59E-02), (7, 7, 0.1141), (7, 8, 2.64E-02), (7, 9, 3.27E-02), (7, 10, 8.1E-03), (8, 1, -7E-04), (8, 2, -1.4E-03), (8, 3, 4.8E-03), (8, 4, 8.8E-03), (8, 5, -1E-03), (8, 6, -2.7E-03), (8, 7, 2.64E-02), (8, 8, 2.43E-02), (8, 9, 4.7E-03), (8, 10, -7E-04), (9, 1, 1E-04), (9, 2, -1E-04), (9, 3, 1.03E-02), (9, 4, 5.5E-03), (9, 5, 2.47E-02), (9, 6, 2.82E-02), (9, 7, 3.27E-02), (9, 8, 4.7E-03), (9, 9, 2.63E-02), (9, 10, 1.4E-03), (10, 1, -6E-04), (10, 2, 1.2E-03), (10, 3, -3.1E-03), (10, 4, -6.2E-03), (10, 5, 1.15E-02), (10, 6, 8.4E-03), (10, 7, 8.1E-03), (10, 8, -7E-04), (10, 9, 1.4E-03), (10, 10, 1.24E-02);


-- ----------------------------------------------------------------------------
-- pfp4_covar_personal
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_covar_person`;
CREATE TABLE `pfp4_covar_person`
  (
  asset_class_i   INT(10) unsigned not null
                  REFERENCES pfp4_asset_classes(asset_class_id) ON DELETE CASCADE,
  asset_class_j   INT(10) unsigned not null
                  REFERENCES pfp4_asset_classes(asset_class_id) ON DELETE CASCADE,
  covar           REAL,
  person          INT(10), -- REFERENCES pfp4_investors(investor_id) ON DELETE CASCADE,
  person_type     CHAR(1) -- i = investor, a = advisor, b = bank
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';
-- NOTE: the user in this table will have to be cleaned up manually (as the cascade on delete cannot work)
  
  
-- ----------------------------------------------------------------------------
-- pfp4_frequencies
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_frequencies`;
CREATE TABLE `pfp4_frequencies`
  (
  frequency_id    CHAR(1) PRIMARY KEY not null,
  frequency_name  VARCHAR(50) NOT NULL
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pfp4_frequencies (frequency_id, frequency_name) VALUES ("M", "Monthly"), ("Q", "Quarterly"), ("S", "Semi-annual"), ("A", "Annual"), ("O", "Once");

-- ----------------------------------------------------------------------------
-- pfp4_cash_flows
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_cash_flows`;
CREATE TABLE `pfp4_cash_flows`
  (
  cash_flow_id  INT(10) unsigned auto_increment PRIMARY KEY not null,
  investor      INT(10) REFERENCES pfp4_investors(investor_id) ON DELETE CASCADE,
  description   VARCHAR(50) NOT NULL,
  amount        DECIMAL(12,2),
  currency      CHAR(3) NOT NULL REFERENCES pfp4_currencies(currency_id) ON DELETE RESTRICT,
  from_date     DATE NOT NULL,
  till_date     DATE NOT NULL,
  frequency     CHAR(1) REFERENCES pfp4_frequencies(frequency_id) ON DELETE RESTRICT
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';


-- ----------------------------------------------------------------------------
-- pfp4_need_levels
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_need_levels`;
CREATE TABLE `pfp4_need_levels`
  (
  need_level_id  INT(10) unsigned PRIMARY KEY not null,
  description VARCHAR(50) NOT NULL
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pfp4_need_levels (need_level_id, description) VALUES (1, "Physiological"), (2, "Security"), (3, "Love/belonging"), (4, "Esteem"), (5, "Self Actualization");

-- ----------------------------------------------------------------------------
-- pfp4_goal_types
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_goal_types`;
CREATE TABLE `pfp4_goal_types`
  (
  goal_type_id  INT(10) unsigned PRIMARY KEY not null,
  description VARCHAR(50) NOT NULL
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pfp4_goal_types (goal_type_id, description) VALUES (0, "unallocated"), (1, "amount@date"), (2, "income from/to"), (3, "rainy day savings"), (4, "amount asap");


-- ----------------------------------------------------------------------------
-- pfp4_goals
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_goals`;
CREATE TABLE `pfp4_goals`
  (
  goal_id          INT(10) unsigned auto_increment PRIMARY KEY not null,
  investor         INT(10) REFERENCES pfp4_investors(investor_id) ON DELETE CASCADE,
  goal_type        INT(10) REFERENCES pfp4_goal_types(goal_type_id) ON DELETE CASCADE,
  description      VARCHAR(50) NOT NULL,
  need_level       INT(10) REFERENCES pfp4_need_levels(need_level_id) ON DELETE RESTRICT,
  realization_age  REAL,
  from_date        DATE DEFAULT NULL,
  till_date        DATE DEFAULT NULL,
  frequency        CHAR(1) REFERENCES pfp4_frequencies(frequency_id) ON DELETE RESTRICT,
  amount           DECIMAL(12,2) not null,
  currency         CHAR(3) NOT NULL REFERENCES pfp4_currencies(currency_id) ON DELETE RESTRICT,
  max_shortfall    DECIMAL(12,2) not null DEFAULT 0,
  priority         INT(10)
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';
  
/* alterations 2014-07-25
alter TABLE pfp4_goals DROP realization_date;
alter table pfp4_goals ADD COLUMN    from_date        DATE;
alter table pfp4_goals ADD COLUMN    till_date        DATE;
alter table pfp4_goals ADD COLUMN goal_type        INT(10) REFERENCES pfp4_goal_types(goal_type_id) ON DELETE CASCADE DEFAULT 1;
update pfp4_goals set goal_type = 1;
alter table pfp4_goals add column   frequency     CHAR(1) REFERENCES pfp4_frequencies(frequency_id) ON DELETE RESTRICT;
*/
/* alterations 2014-08-24

mysql> ALTER TABLE  pfp4_goals CHANGE importance priority INT(10);
*/
-- ----------------------------------------------------------------------------
-- pfp4_portfolios
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_portfolios`;
DROP TABLE IF EXISTS `pfp4_portfolios`;
CREATE TABLE `pfp4_portfolios`
  (
  portfolio_id INT(10) unsigned PRIMARY KEY not null,
  description VARCHAR(50) NOT NULL
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pfp4_portfolios (portfolio_id, description) VALUES (1, 'Portfolio Nbr. 1'), (2, 'Portfolio Nbr. 2'), (3, 'Portfolio Nbr. 3'), (4, 'Portfolio Nbr. 4'), (5, 'Portfolio Nbr. 5'), (6, 'Portfolio Nbr. 6'), (7, 'Portfolio Nbr. 7'), (8, 'Portfolio Nbr. 8'), (9, 'Portfolio Nbr. 9'), (10, 'Portfolio Nbr. 10'), (11, 'Portfolio Nbr. 11'), (12, 'Portfolio Nbr. 12'), (13, 'Portfolio Nbr. 13'), (14, 'Portfolio Nbr. 14'), (15, 'Portfolio Nbr. 15'), (16, 'Portfolio Nbr. 16'), (17, 'Portfolio Nbr. 17'), (18, 'Portfolio Nbr. 18'), (19, 'Portfolio Nbr. 19'), (20, 'Portfolio Nbr. 20'), (21, 'Portfolio Nbr. 21'), (22, 'Portfolio Nbr. 22'), (23, 'Portfolio Nbr. 23'), (24, 'Portfolio Nbr. 24'), (25, 'Portfolio Nbr. 25'), (26, 'Portfolio Nbr. 26'), (27, 'Portfolio Nbr. 27'), (28, 'Portfolio Nbr. 28'), (29, 'Portfolio Nbr. 29'), (30, 'Portfolio Nbr. 30'), (31, 'Portfolio Nbr. 31'), (32, 'Portfolio Nbr. 32'), (33, 'Portfolio Nbr. 33'), (34, 'Portfolio Nbr. 34'), (35, 'Portfolio Nbr. 35'), (36, 'Portfolio Nbr. 36'), (37, 'Portfolio Nbr. 37'), (38, 'Portfolio Nbr. 38'), (39, 'Portfolio Nbr. 39'), (40, 'Portfolio Nbr. 40'), (41, 'Portfolio Nbr. 41'), (42, 'Portfolio Nbr. 42'), (43, 'Portfolio Nbr. 43'), (44, 'Portfolio Nbr. 44'), (45, 'Portfolio Nbr. 45'), (46, 'Portfolio Nbr. 46'), (47, 'Portfolio Nbr. 47'), (48, 'Portfolio Nbr. 48'), (49, 'Portfolio Nbr. 49'), (50, 'Portfolio Nbr. 50'), (51, 'Portfolio Nbr. 51'), (52, 'Portfolio Nbr. 52'), (53, 'Portfolio Nbr. 53'), (54, 'Portfolio Nbr. 54'), (55, 'Portfolio Nbr. 55'), (56, 'Portfolio Nbr. 56'), (57, 'Portfolio Nbr. 57'), (58, 'Portfolio Nbr. 58'), (59, 'Portfolio Nbr. 59'), (60, 'Portfolio Nbr. 60'), (61, 'Portfolio Nbr. 61'), (62, 'Portfolio Nbr. 62'), (63, 'Portfolio Nbr. 63'), (64, 'Portfolio Nbr. 64'), (65, 'Portfolio Nbr. 65');

-- ----------------------------------------------------------------------------
-- pfp4_portfolios_asset_classes
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_portfolio_compositions`;
CREATE TABLE `pfp4_portfolio_compositions`
  (
  portfolio   int(10) REFERENCES pfp4_portfolios ON DELETE CASCADE,
  asset_class INT(10) REFERENCES pfp4_asset_classes ON DELETE RESTRICT,
  percentage DECIMAL(5,2),
  PRIMARY KEY (portfolio, asset_class)
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pfp4_portfolio_compositions VALUES (1, 1, 1), (2, 1, 0.9), (2, 2, 0.1), (3, 1, 0.9), (3, 2, 5E-02), (3, 3, 2.5E-02), (3, 4, 2.5E-02), (4, 1, 0.8), (4, 2, 0.1), (4, 3, 5E-02), (4, 4, 5E-02), (5, 1, 0.8), (5, 2, 8E-02), (5, 3, 6E-02), (5, 4, 6E-02), (6, 1, 0.7), (6, 2, 0.3), (7, 1, 0.6), (7, 2, 0.2), (7, 3, 0.1), (7, 4, 0.1), (8, 1, 0.6), (8, 2, 0.2), (8, 5, 0.2), (9, 1, 0.6), (9, 2, 0.1), (9, 3, 5E-02), (9, 4, 5E-02), (9, 5, 0.1), (9, 6, 5E-02), (9, 7, 5E-02), (10, 1, 0.6), (10, 2, 0.15), (10, 3, 2E-02), (10, 4, 2E-02), (10, 5, 0.1), (10, 6, 3E-02), (10, 7, 2E-02), (10, 8, 2E-02), (10, 9, 2E-02), (10, 10, 2E-02), (11, 1, 0.5), (11, 2, 0.5), (12, 1, 0.5), (12, 2, 0.3), (12, 5, 0.2), (13, 1, 0.5), (13, 2, 0.2), (13, 5, 0.2), (13, 6, 5E-02), (13, 7, 5E-02), (14, 1, 0.5), (14, 2, 0.1), (14, 3, 5E-02), (14, 4, 5E-02), (14, 5, 0.1), (14, 6, 0.1), (14, 7, 0.1), (15, 1, 0.5), (15, 2, 0.125), (15, 3, 2.5E-02), (15, 4, 2.5E-02), (15, 5, 0.2), (15, 6, 2.5E-02), (15, 7, 2.5E-02), (15, 8, 2.5E-02), (15, 9, 2.5E-02), (15, 10, 2.5E-02), (16, 1, 0.5), (16, 2, 0.24), (16, 3, 1E-02), (16, 4, 1E-02), (16, 5, 0.2), (16, 6, 1E-02), (16, 7, 1E-02), (16, 8, 1E-02), (16, 10, 1E-02), (17, 1, 0.4), (17, 2, 0.6), (18, 1, 0.4), (18, 2, 0.3), (18, 5, 0.3), (19, 1, 0.4), (19, 2, 0.2), (19, 5, 0.4), (20, 1, 0.4), (20, 2, 0.2), (20, 5, 0.3), (20, 6, 5E-02), (20, 7, 5E-02), (21, 1, 0.4), (21, 2, 0.1), (21, 3, 5E-02), (21, 4, 5E-02), (21, 5, 0.15), (21, 6, 5E-02), (21, 7, 5E-02), (21, 8, 5E-02), (21, 9, 5E-02), (21, 10, 5E-02), (22, 1, 0.3), (22, 2, 0.7), (23, 1, 0.3), (23, 2, 0.4), (23, 5, 0.3), (24, 1, 0.3), (24, 2, 0.3), (24, 5, 0.4), (25, 1, 0.3), (25, 5, 0.7), (26, 1, 0.3), (26, 2, 0.2), (26, 3, 5E-02), (26, 4, 5E-02), (26, 5, 0.3), (26, 6, 5E-02), (26, 7, 5E-02), (27, 1, 0.3), (27, 2, 0.2), (27, 3, 5E-02), (27, 4, 5E-02), (27, 5, 0.21), (27, 6, 5E-02), (27, 7, 5E-02), (27, 8, 3E-02), (27, 9, 3E-02), (27, 10, 3E-02), (28, 1, 0.2), (28, 2, 0.8), (29, 1, 0.2), (29, 2, 0.6), (29, 3, 0.1), (29, 4, 0.1), (30, 1, 0.2), (30, 2, 0.4), (30, 5, 0.4), (31, 1, 0.2), (31, 2, 0.3), (31, 5, 0.5), (32, 1, 0.2), (32, 2, 0.4), (32, 5, 0.2), (32, 6, 0.1), (32, 7, 0.1), (33, 1, 0.2), (33, 2, 0.3), (33, 5, 0.5), (34, 1, 0.2), (34, 2, 0.1), (34, 5, 0.6), (34, 6, 5E-02), (34, 7, 5E-02), (35, 1, 0.2), (35, 2, 0.1), (35, 5, 0.62), (35, 6, 2.5E-02), (35, 7, 2.5E-02), (35, 8, 1E-02), (35, 9, 1E-02), (35, 10, 1E-02), (36, 1, 0.1), (36, 2, 0.9), (37, 1, 0.1), (37, 2, 0.5), (37, 5, 0.4), (38, 1, 0.1), (38, 2, 0.2), (38, 5, 0.7), (39, 1, 0.1), (39, 5, 0.9), (40, 1, 0.1), (40, 2, 0.3), (40, 3, 0.1), (40, 4, 0.1), (40, 5, 0.3), (40, 6, 5E-02), (40, 7, 5E-02), (41, 1, 0.1), (41, 2, 0.3), (41, 3, 5E-02), (41, 4, 5E-02), (41, 5, 0.2), (41, 6, 0.15), (41, 7, 0.15), (42, 1, 0.1), (42, 2, 0.2), (42, 5, 0.25), (42, 6, 0.15), (42, 7, 0.15), (42, 8, 5E-02), (42, 9, 5E-02), (42, 10, 5E-02), (43, 2, 1), (44, 2, 0.8), (44, 3, 0.1), (44, 4, 0.1), (45, 2, 0.8), (45, 5, 0.2), (46, 2, 0.6), (46, 5, 0.4), (47, 2, 0.6), (47, 3, 0.2), (47, 4, 0.2), (48, 2, 0.6), (48, 3, 0.1), (48, 4, 0.1), (48, 5, 0.1), (48, 6, 0.1), (49, 2, 0.6), (49, 5, 0.2), (49, 6, 0.1), (49, 7, 0.1), (50, 2, 0.6), (50, 5, 0.3), (50, 6, 5E-02), (50, 7, 5E-02), (51, 2, 0.4), (51, 5, 0.6), (52, 2, 0.4), (52, 5, 0.4), (52, 6, 0.1), (52, 7, 0.1), (53, 2, 0.4), (53, 5, 0.3), (53, 6, 0.1), (53, 7, 0.1), (53, 8, 5E-02), (53, 9, 5E-02), (54, 2, 0.4), (54, 5, 0.3), (54, 6, 0.1), (54, 7, 0.1), (54, 8, 5E-02), (54, 10, 5E-02), (55, 2, 0.2), (55, 5, 0.8), (56, 2, 0.2), (56, 3, 0.1), (56, 4, 0.1), (56, 5, 0.6), (57, 2, 0.2), (57, 3, 5E-02), (57, 4, 5E-02), (57, 5, 0.6), (57, 6, 5E-02), (57, 7, 5E-02), (58, 2, 0.2), (58, 5, 0.45), (58, 6, 0.1), (58, 7, 0.1), (58, 8, 5E-02), (58, 9, 5E-02), (58, 10, 5E-02), (59, 5, 1), (60, 5, 0.8), (60, 6, 0.1), (60, 7, 0.1), (61, 5, 0.65), (61, 6, 0.1), (61, 7, 0.1), (61, 8, 5E-02), (61, 9, 5E-02), (61, 10, 5E-02), (62, 5, 0.45), (62, 6, 0.2), (62, 7, 0.2), (62, 8, 5E-02), (62, 9, 5E-02), (62, 10, 5E-02), (63, 5, 0.3), (63, 6, 0.2), (63, 7, 0.2), (63, 8, 0.1), (63, 9, 0.1), (63, 10, 0.1), (64, 1, 
0.1), (64, 2, 0.1), (64, 3, 0.1), (64, 4, 0.1), (64, 5, 0.1), (64, 6, 0.1), (64, 7, 0.1), (64, 8, 0.1), (64, 9, 0.1), (64, 10, 0.1), (65, 1, 0.1), (65, 2, 0.2), (65, 3, 5E-02), (65, 4, 5E-02), (65, 5, 0.25), (65, 6, 0.1), (65, 7, 0.1), (65, 8, 5E-02), (65, 9, 5E-02), (65, 10, 5E-02) ;

-- test:
select portfolio, sum(percentage) from pfp4_portfolio_compositions GROUP BY PORTFOLIO;
CREATE TABLE `pfp4_portfolios`
  (
  portfolio_id INT(10) unsigned PRIMARY KEY not null,
  description VARCHAR(50) NOT NULL
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pfp4_portfolios (portfolio_id, description) VALUES (1, 'Portfolio Nbr. 1'), (2, 'Portfolio Nbr. 2'), (3, 'Portfolio Nbr. 3'), (4, 'Portfolio Nbr. 4'), (5, 'Portfolio Nbr. 5'), (6, 'Portfolio Nbr. 6'), (7, 'Portfolio Nbr. 7'), (8, 'Portfolio Nbr. 8'), (9, 'Portfolio Nbr. 9'), (10, 'Portfolio Nbr. 10'), (11, 'Portfolio Nbr. 11'), (12, 'Portfolio Nbr. 12'), (13, 'Portfolio Nbr. 13'), (14, 'Portfolio Nbr. 14'), (15, 'Portfolio Nbr. 15'), (16, 'Portfolio Nbr. 16'), (17, 'Portfolio Nbr. 17'), (18, 'Portfolio Nbr. 18'), (19, 'Portfolio Nbr. 19'), (20, 'Portfolio Nbr. 20'), (21, 'Portfolio Nbr. 21'), (22, 'Portfolio Nbr. 22'), (23, 'Portfolio Nbr. 23'), (24, 'Portfolio Nbr. 24'), (25, 'Portfolio Nbr. 25'), (26, 'Portfolio Nbr. 26'), (27, 'Portfolio Nbr. 27'), (28, 'Portfolio Nbr. 28'), (29, 'Portfolio Nbr. 29'), (30, 'Portfolio Nbr. 30'), (31, 'Portfolio Nbr. 31'), (32, 'Portfolio Nbr. 32'), (33, 'Portfolio Nbr. 33'), (34, 'Portfolio Nbr. 34'), (35, 'Portfolio Nbr. 35'), (36, 'Portfolio Nbr. 36'), (37, 'Portfolio Nbr. 37'), (38, 'Portfolio Nbr. 38'), (39, 'Portfolio Nbr. 39'), (40, 'Portfolio Nbr. 40'), (41, 'Portfolio Nbr. 41'), (42, 'Portfolio Nbr. 42'), (43, 'Portfolio Nbr. 43'), (44, 'Portfolio Nbr. 44'), (45, 'Portfolio Nbr. 45'), (46, 'Portfolio Nbr. 46'), (47, 'Portfolio Nbr. 47'), (48, 'Portfolio Nbr. 48'), (49, 'Portfolio Nbr. 49'), (50, 'Portfolio Nbr. 50'), (51, 'Portfolio Nbr. 51'), (52, 'Portfolio Nbr. 52'), (53, 'Portfolio Nbr. 53'), (54, 'Portfolio Nbr. 54'), (55, 'Portfolio Nbr. 55'), (56, 'Portfolio Nbr. 56'), (57, 'Portfolio Nbr. 57'), (58, 'Portfolio Nbr. 58'), (59, 'Portfolio Nbr. 59'), (60, 'Portfolio Nbr. 60'), (61, 'Portfolio Nbr. 61'), (62, 'Portfolio Nbr. 62'), (63, 'Portfolio Nbr. 63'), (64, 'Portfolio Nbr. 64'), (65, 'Portfolio Nbr. 65');

-- ----------------------------------------------------------------------------
-- pfp4_portfolios_asset_classes
-- ----------------------------------------------------------------------------
DROP TABLE IF EXISTS `pfp4_portfolio_compositions`;
CREATE TABLE `pfp4_portfolio_compositions`
  (
  portfolio   int(10) REFERENCES pfp4_portfolios ON DELETE CASCADE,
  asset_class INT(10) REFERENCES pfp4_asset_classes ON DELETE RESTRICT,
  percentage DECIMAL(5,2),
  PRIMARY KEY (portfolio, asset_class)
  ) ENGINE INNODB
  COLLATE 'utf8_general_ci';

INSERT INTO pfp4_portfolio_compositions VALUES (1, 1, 1), (2, 1, 0.9), (2, 2, 0.1), (3, 1, 0.9), (3, 2, 5E-02), (3, 3, 2.5E-02), (3, 4, 2.5E-02), (4, 1, 0.8), (4, 2, 0.1), (4, 3, 5E-02), (4, 4, 5E-02), (5, 1, 0.8), (5, 2, 8E-02), (5, 3, 6E-02), (5, 4, 6E-02), (6, 1, 0.7), (6, 2, 0.3), (7, 1, 0.6), (7, 2, 0.2), (7, 3, 0.1), (7, 4, 0.1), (8, 1, 0.6), (8, 2, 0.2), (8, 5, 0.2), (9, 1, 0.6), (9, 2, 0.1), (9, 3, 5E-02), (9, 4, 5E-02), (9, 5, 0.1), (9, 6, 5E-02), (9, 7, 5E-02), (10, 1, 0.6), (10, 2, 0.15), (10, 3, 2E-02), (10, 4, 2E-02), (10, 5, 0.1), (10, 6, 3E-02), (10, 7, 2E-02), (10, 8, 2E-02), (10, 9, 2E-02), (10, 10, 2E-02), (11, 1, 0.5), (11, 2, 0.5), (12, 1, 0.5), (12, 2, 0.3), (12, 5, 0.2), (13, 1, 0.5), (13, 2, 0.2), (13, 5, 0.2), (13, 6, 5E-02), (13, 7, 5E-02), (14, 1, 0.5), (14, 2, 0.1), (14, 3, 5E-02), (14, 4, 5E-02), (14, 5, 0.1), (14, 6, 0.1), (14, 7, 0.1), (15, 1, 0.5), (15, 2, 0.125), (15, 3, 2.5E-02), (15, 4, 2.5E-02), (15, 5, 0.2), (15, 6, 2.5E-02), (15, 7, 2.5E-02), (15, 8, 2.5E-02), (15, 9, 2.5E-02), (15, 10, 2.5E-02), (16, 1, 0.5), (16, 2, 0.24), (16, 3, 1E-02), (16, 4, 1E-02), (16, 5, 0.2), (16, 6, 1E-02), (16, 7, 1E-02), (16, 8, 1E-02), (16, 10, 1E-02), (17, 1, 0.4), (17, 2, 0.6), (18, 1, 0.4), (18, 2, 0.3), (18, 5, 0.3), (19, 1, 0.4), (19, 2, 0.2), (19, 5, 0.4), (20, 1, 0.4), (20, 2, 0.2), (20, 5, 0.3), (20, 6, 5E-02), (20, 7, 5E-02), (21, 1, 0.4), (21, 2, 0.1), (21, 3, 5E-02), (21, 4, 5E-02), (21, 5, 0.15), (21, 6, 5E-02), (21, 7, 5E-02), (21, 8, 5E-02), (21, 9, 5E-02), (21, 10, 5E-02), (22, 1, 0.3), (22, 2, 0.7), (23, 1, 0.3), (23, 2, 0.4), (23, 5, 0.3), (24, 1, 0.3), (24, 2, 0.3), (24, 5, 0.4), (25, 1, 0.3), (25, 5, 0.7), (26, 1, 0.3), (26, 2, 0.2), (26, 3, 5E-02), (26, 4, 5E-02), (26, 5, 0.3), (26, 6, 5E-02), (26, 7, 5E-02), (27, 1, 0.3), (27, 2, 0.2), (27, 3, 5E-02), (27, 4, 5E-02), (27, 5, 0.21), (27, 6, 5E-02), (27, 7, 5E-02), (27, 8, 3E-02), (27, 9, 3E-02), (27, 10, 3E-02), (28, 1, 0.2), (28, 2, 0.8), (29, 1, 0.2), (29, 2, 0.6), (29, 3, 0.1), (29, 4, 0.1), (30, 1, 0.2), (30, 2, 0.4), (30, 5, 0.4), (31, 1, 0.2), (31, 2, 0.3), (31, 5, 0.5), (32, 1, 0.2), (32, 2, 0.4), (32, 5, 0.2), (32, 6, 0.1), (32, 7, 0.1), (33, 1, 0.2), (33, 2, 0.3), (33, 5, 0.5), (34, 1, 0.2), (34, 2, 0.1), (34, 5, 0.6), (34, 6, 5E-02), (34, 7, 5E-02), (35, 1, 0.2), (35, 2, 0.1), (35, 5, 0.62), (35, 6, 2.5E-02), (35, 7, 2.5E-02), (35, 8, 1E-02), (35, 9, 1E-02), (35, 10, 1E-02), (36, 1, 0.1), (36, 2, 0.9), (37, 1, 0.1), (37, 2, 0.5), (37, 5, 0.4), (38, 1, 0.1), (38, 2, 0.2), (38, 5, 0.7), (39, 1, 0.1), (39, 5, 0.9), (40, 1, 0.1), (40, 2, 0.3), (40, 3, 0.1), (40, 4, 0.1), (40, 5, 0.3), (40, 6, 5E-02), (40, 7, 5E-02), (41, 1, 0.1), (41, 2, 0.3), (41, 3, 5E-02), (41, 4, 5E-02), (41, 5, 0.2), (41, 6, 0.15), (41, 7, 0.15), (42, 1, 0.1), (42, 2, 0.2), (42, 5, 0.25), (42, 6, 0.15), (42, 7, 0.15), (42, 8, 5E-02), (42, 9, 5E-02), (42, 10, 5E-02), (43, 2, 1), (44, 2, 0.8), (44, 3, 0.1), (44, 4, 0.1), (45, 2, 0.8), (45, 5, 0.2), (46, 2, 0.6), (46, 5, 0.4), (47, 2, 0.6), (47, 3, 0.2), (47, 4, 0.2), (48, 2, 0.6), (48, 3, 0.1), (48, 4, 0.1), (48, 5, 0.1), (48, 6, 0.1), (49, 2, 0.6), (49, 5, 0.2), (49, 6, 0.1), (49, 7, 0.1), (50, 2, 0.6), (50, 5, 0.3), (50, 6, 5E-02), (50, 7, 5E-02), (51, 2, 0.4), (51, 5, 0.6), (52, 2, 0.4), (52, 5, 0.4), (52, 6, 0.1), (52, 7, 0.1), (53, 2, 0.4), (53, 5, 0.3), (53, 6, 0.1), (53, 7, 0.1), (53, 8, 5E-02), (53, 9, 5E-02), (54, 2, 0.4), (54, 5, 0.3), (54, 6, 0.1), (54, 7, 0.1), (54, 8, 5E-02), (54, 10, 5E-02), (55, 2, 0.2), (55, 5, 0.8), (56, 2, 0.2), (56, 3, 0.1), (56, 4, 0.1), (56, 5, 0.6), (57, 2, 0.2), (57, 3, 5E-02), (57, 4, 5E-02), (57, 5, 0.6), (57, 6, 5E-02), (57, 7, 5E-02), (58, 2, 0.2), (58, 5, 0.45), (58, 6, 0.1), (58, 7, 0.1), (58, 8, 5E-02), (58, 9, 5E-02), (58, 10, 5E-02), (59, 5, 1), (60, 5, 0.8), (60, 6, 0.1), (60, 7, 0.1), (61, 5, 0.65), (61, 6, 0.1), (61, 7, 0.1), (61, 8, 5E-02), (61, 9, 5E-02), (61, 10, 5E-02), (62, 5, 0.45), (62, 6, 0.2), (62, 7, 0.2), (62, 8, 5E-02), (62, 9, 5E-02), (62, 10, 5E-02), (63, 5, 0.3), (63, 6, 0.2), (63, 7, 0.2), (63, 8, 0.1), (63, 9, 0.1), (63, 10, 0.1), (64, 1, 
0.1), (64, 2, 0.1), (64, 3, 0.1), (64, 4, 0.1), (64, 5, 0.1), (64, 6, 0.1), (64, 7, 0.1), (64, 8, 0.1), (64, 9, 0.1), (64, 10, 0.1), (65, 1, 0.1), (65, 2, 0.2), (65, 3, 5E-02), (65, 4, 5E-02), (65, 5, 0.25), (65, 6, 0.1), (65, 7, 0.1), (65, 8, 5E-02), (65, 9, 5E-02), (65, 10, 5E-02) ;

-- test:
select portfolio, sum(percentage) from pfp4_portfolio_compositions GROUP BY PORTFOLIO;



-- insert into pfp4_investors (select * from tbl_investors);
-- insert into pfp4_goals (select * from tbl_goals);
-- insert into pfp4_cash_flows (select * from tbl_cash_flows);
-- insert into pfp4_preferences (select * from tbl_preferences);
