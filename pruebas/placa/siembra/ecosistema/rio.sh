# bash rio.sh old.txt new.txt base: the same eight places, 24 starts each
cd "$(dirname "$0")"; bash duelo.sh $1 $2 24 $3 calma:14,100,0,0 fino:14,60,0,0 corr20:14,100,0,20000 corr40:14,100,0,40000 espeso200:14,200,0,0 espeso400:14,400,0,0 franjas200:14,100,200,0 franjas400:14,100,400,0
