void FF(int Speed,int Encoder)
{  
  moveStraightSnapToNearest(0, Speed, Encoder, 1.0, 0.2, 1.0, 1);
  ao();delay(50);
}
void BB(int Speed,int Encoder)
{
  moveStraightSnapToNearest(1, Speed, Encoder, 1.0, 0.2, 1.0, 1);
  ao();delay(50);
}
void FF(int Speed,int Encoder,char select)
{  
  moveStraightSnapToNearest(0, Speed, Encoder, 1.0, 0.2, 1.0, 1);
  ao();delay(200);
  if(select=='R'){turnByAngle_fix(0,90);}
  if(select=='L'){turnByAngle_fix(0,-90);}
  ao();delay(200);
}
void BB(int Speed,int Encoder,char select)
{
  moveStraightSnapToNearest(1, Speed, Encoder, 1.0, 0.2, 1.0, 1);
  ao();delay(200);
  if(select=='R'){turnByAngle_fix(0,90);}
  if(select=='L'){turnByAngle_fix(0,-90);}
  ao();delay(200);
}