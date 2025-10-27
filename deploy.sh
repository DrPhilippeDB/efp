#!/bin/bash

# options
# o = output file name

OUTFILE="out.cgi"
INFILE="efp.cpp"
PASSWORD=""

while getopts "i:o:lp:" OPT; do
 case $OPT in
  o) OUTFILE=$OPTARG ;;
  i) INFILE=$OPTARG ;;
  l) LOCAL="YES";;
  p) PASSWORD=$OPTARG ;;
  *) echo "Invalid argument -$OPTARG. Valid options are -o (outputfile), -l (local) and -p (root password)"
     exit 1
     ;;
 esac
done

if [ "$LOCAL" == "YES"  ]
  then
  LIBCGICCsubDIR=""
  else
  LIBCGICCsubDIR="/x86_64-linux-gnu"
  fi

CPPCMD="g++ -Wall  -I/usr/include/cppconn  $INFILE -o /usr/lib/cgi-bin/$OUTFILE -lmysqlcppconn /usr/lib$LIBCGICCsubDIR/libcgicc.a -std=c++11  -finline-small-functions"

echo -----------------------------------------------
echo ---------------[starting]----------------------
echo -----------------------------------------------
if [ "$LOCAL" == "YES"  ]
  then
  if [ -z "$PASSWORD" ]
    then
    echo -n "sudo password: "
    read -s PASSWORD
    fi
  echo $PASSWORD | sudo -S rsync -av /home/philippe/Documents/dev/goal_ranking/efp/www/ /var/www/html/efp
  echo $PASSWORD | sudo -S $CPPCMD
  else
  rsync -av /home/efp/www/ /var/www/html/maslowian.com/efp
  $CPPCMD
  fi
echo -----------------------------------------------
echo ---------------[ended]-------------------------
echo -----------------------------------------------
