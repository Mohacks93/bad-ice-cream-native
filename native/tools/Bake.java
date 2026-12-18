import com.jpexs.decompiler.flash.SWF;
import com.jpexs.decompiler.flash.tags.DefineSpriteTag;
import com.jpexs.decompiler.flash.timeline.*;
import com.jpexs.decompiler.flash.exporters.commonshape.Matrix;
import com.jpexs.decompiler.flash.types.*;
import java.io.*;
import java.awt.image.BufferedImage;
import javax.imageio.ImageIO;

// Build-time only. Evaluate nested display lists with the parent stopped on its label.
class Bake {
 static SWF file;
 static File dir;
 static Timeline timeline(int id){
  return id==0?file.getTimeline():((DefineSpriteTag)file.getCharacter(id)).getTimeline();
 }
 static void render(int id,int frame,int time,String path,int x,int y,int w,int h)throws Exception{
  var t=timeline(id);
  var image=SWF.frameToImageGet(t,frame,time,null,0,new RECT(x*20,(x+w)*20,y*20,(y+h)*20),new Matrix(),new CXFORMWITHALPHA(),null,1,false,0);
  ImageIO.write(image.getBufferedImage(),"png",new File(dir,path+".png"));
 }
 static void clip(int id,int index,int count,boolean held,int x,int y,int w,int h)throws Exception{
  var t=timeline(id);
  var parent=t.getFrame(index);
  if(held)for(var d:parent.layers.values())d.time=0;
  String key=id+"_"+index;
  String label=parent.labels.isEmpty()?"_":parent.labels.get(0);
  System.out.printf("%s %s %d %d %d%n",key,label,count,x,y);
  for(int j=0;j<count;j++){
   // big_smackcopy_280 stops on its blank frame 11. FFDec evaluates
   // nested timelines modulo their length without running frame scripts.
   if(j==10&&label.equals("Die")){
    var impact=parent.layers.get(1);
    if(impact==null||impact.characterId!=3762||!timeline(3762).getFrame(10).layers.isEmpty())
     throw new IllegalStateException("Unexpected death timeline "+key);
    parent.layers.remove(1);
   }
   render(id,held?index:j+index,held?j:0,key+"_"+j,x,y,w,h);
  }
 }
 static void whole(int id,int x,int y,int w,int h)throws Exception{
  clip(id,0,timeline(id).getFrameCount(),false,x,y,w,h);
 }
 static void held(int id,int f,int n)throws Exception{clip(id,f,n,true,-128,-128,256,256);}
 public static void main(String[] args)throws Exception{
  file=new SWF(new FileInputStream(args[0]),false);dir=new File(args[1]);
  if(args.length==2){
  for(int id:new int[]{4038,4271,3807,2516,2297,2228,2163,2963,3157,2659,3391,2096,2451,1780,1085,1060,1035,1010,803,952,927,838,902,3493,1909,1820,1822,1844,1866,1912,5340}){
   var t=timeline(id);
   for(int f=0;f<t.getFrameCount();f++){
    var state=t.getFrame(f);
    if(state.labels.isEmpty()&&f>0)continue;
    int count=1;
    for(var d:state.layers.values())if(file.getCharacter(d.characterId) instanceof DefineSpriteTag child)
      count=Math.max(count,child.getTimeline().getFrameCount());
    if(id==5340)clip(id,f,80,true,0,0,254,196);
    else held(id,f,count);
   }
  }
  for(int id:new int[]{1789,1798,5065,3389,429,718,570,5297,5304,5081,5092}){
   if(id==570) whole(id,-32,-34,64,68);
   else if(id==5297)whole(id,-30,-24,268,230);
   else if(id==5304)whole(id,0,0,348,186);
   else if(id==5081||id==5092)whole(id,-60,-65,160,119);
   else whole(id,-100,-100,200,200);
  }
  clip(985,0,16,false,-100,-100,200,200);
  clip(985,20,92,false,-100,-100,200,200);
  clip(985,112,83,false,-100,-100,200,200);
  held(985,195,1);held(985,196,16);held(985,197,20);
  int[] lengths={160,130,120,87,200};
  for(int f=0;f<5;f++){
   timeline(4833).getFrame(f).layers.keySet().removeIf(k->k!=1);
   clip(4833,f,lengths[f],true,68,67,310,192);
  }
  for(int f=0;f<7;f++){
   var state=timeline(682).getFrame(f);
   state.layers.keySet().removeIf(k->k>=17);
   int n=1;
   for(var d:state.layers.values())if(file.getCharacter(d.characterId) instanceof DefineSpriteTag child)
      n=Math.max(n,child.getTimeline().getFrameCount());
   clip(682,f,n,true,-124,-230,248,332);
  }
  }
  // Original static-object registration points and nested chimney animation.
  for(int id:new int[]{3160,5052,4863,4866,4869,4872,4968,4971,4974,4977,4980,4983,4986,4989,4992,5046,5037,5049,4995,4998,5001,5004,4962,4965,4899,4902,4905,4875,5019,4908,4911,4914,4917,4920,4923,4878,4926,4929,4932,4935,4938,4941,4944,4947,4950,4953,4956,4959,4857,4860,4881,5022,5025,5040,5043,5028,5031,5034,5007,5010,5013,5016}){
   clip(id,0,id==4899||id==5010||id==5013?42:1,true,-80,-246,362,448);
  }
  whole(5069,-40,-40,80,80);whole(5070,-40,-40,80,80);
  whole(739,-4,-27,64,69);
  for(int i=0;i<20;i++){
   timeline(778).getFrame(i).layers.remove(2);
   held(778,i,1);
  }
  for(int id:new int[]{4353,4357,4337,4343,4323,4329}){
   var t=timeline(id);
   for(int f=0;f<t.getFrameCount();f++){
    var state=t.getFrame(f);
    if(state.labels.isEmpty()&&f>0)continue;
    state.layers.values().removeIf(d->d.characterId==418);
    held(id,f,1);
   }
  }
  // Popups contain dynamic fonts and portraits supplied by the game.
  for(int f:new int[]{14,18,22,26,30,40,50,60,70}){
   var state=timeline(4853).getFrame(f);
   state.layers.values().removeIf(d->d.characterId==418||d.characterId==4852||
     (d.characterId>=4382&&d.characterId<=4386));
   clip(4853,f,1,true,-222,-135,444,270);
  }
  for(int f=0;f<6;f++)held(4852,f,1);
  System.exit(0);
 }
}
