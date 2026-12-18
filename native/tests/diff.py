from PIL import Image
import numpy as np
def compare(ref,port,rect,exceptions=[]):
 def rgb(n):return np.array(Image.open(n).convert('RGB')).astype(int)
 a=rgb(ref);b=rgb(port)
 x,y,r,d=rect
 delta=abs(a-b).max(axis=2)
 for l,t,w,h in exceptions:delta[t:h,l:w]=0
 delta=delta[y:d,x:r]
 return round((delta>0).mean()*100,2),round((delta>20).mean()*100,2)
if __name__=='__main__':
 for i in range(1,41):
  print(i,*compare(f'.build/check/original-{i}.png',f'.build/survey/gallery-map-{i}.png',(214,0,764,550)))
 for i,j,box in [(24,921,(344,460,634,514)),(34,934,(327,266,648,436)),(44,44,(255,45,724,374)),(55,55,(255,45,724,374)),(65,65,(255,45,724,374)),(75,75,(282,45,696,500)),(85,85,(282,82,696,462)),(115,115,(284,67,694,472)),(1,1,(322,197,656,353))]+[(i,i,(282,82,696,462))for i in [*range(105,110),*range(11,15)]]:
  print('ui',i,*compare(f'/tmp/bicref/full{j}.png',f'.build/survey/gallery-{i}.png',box))
