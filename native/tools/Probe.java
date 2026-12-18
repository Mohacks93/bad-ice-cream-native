import com.jpexs.decompiler.flash.SWF;
import com.jpexs.decompiler.flash.tags.DefineSpriteTag;
import com.jpexs.decompiler.flash.timeline.*;
import com.jpexs.decompiler.flash.exporters.commonshape.Matrix;
import com.jpexs.decompiler.flash.types.*;
import java.io.*;
import java.awt.image.BufferedImage;
import javax.imageio.ImageIO;

// Build-time only. Evaluate nested display lists with the parent stopped on its label.
class Probe {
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
  for(int j=0;j<count;j++)render(id,held?index:j+index,held?j:0,key+"_"+j,x,y,w,h);
 }
 static void whole(int id,int x,int y,int w,int h)throws Exception{
  clip(id,0,timeline(id).getFrameCount(),false,x,y,w,h);
 }
 static void held(int id,int f,int n)throws Exception{clip(id,f,n,true,-128,-128,256,256);}
 public static void main(String[] args)throws Exception{
  file=new SWF(new FileInputStream(args[0]),false);dir=new File(args[1]);
  for(int i=2;i<args.length;i++){
    String[] p=args[i].split(":");
    int id=Integer.parseInt(p[0]),f=Integer.parseInt(p[1]);
    if(f<0){System.out.println(id+" "+timeline(id).getFrameCount());continue;}
    var t=timeline(id).getFrame(f);
    for(var d:t.layers.values()){
      var m=d.matrix;
      System.out.println(id+"_"+f+" "+d.depth+" "+d.characterId+" "+d.instanceName+" "+(m==null?"-":m.translateX/20.+" "+m.translateY/20.+" "+m.getScaleXFloat()+" "+m.getScaleYFloat()+" "+(d.colorTransForm==null?256:d.colorTransForm.getAlphaMulti())));
    }
    if(p.length>2){int depth=Integer.parseInt(p[2]);t.layers.keySet().removeIf(k->k!=depth);render(id,f,0,args[i],0,0,550,550);}
  }
  System.exit(0);
 }
}
