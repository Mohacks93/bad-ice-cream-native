import com.jpexs.decompiler.flash.SWF;
import com.jpexs.decompiler.flash.timeline.*;
import com.jpexs.decompiler.flash.tags.DefineSpriteTag;
import com.jpexs.decompiler.flash.exporters.commonshape.Matrix;
import com.jpexs.decompiler.flash.types.*;
import java.util.*;
import java.io.*;
import javax.imageio.ImageIO;

// Export in the original stage coordinate system, including the registration
// point of the intro and the separate copyright layer on the root timeline.
class Intro {
 static File folder;
 static Timeline stage;
 static void render(int time,String name) throws Exception {
  var image=SWF.frameToImageGet(stage,15,time,null,0,new RECT(0,11000,0,11000),
   new Matrix(),new CXFORMWITHALPHA(),null,1,false,0);
  ImageIO.write(image.getBufferedImage(),"png",new File(folder,name+".png"));
 }
 public static void main(String[] args)throws Exception{
  var file=new SWF(new FileInputStream(args[0]),false);
  folder=new File(args[1]);stage=file.getTimeline();
  var root=stage.getFrame(15).layers;
  var intro=root.get(2);
  intro.time=0;
  root.keySet().removeIf(k->k!=778);
  render(0,"credit");
  root.clear();root.put(2,intro);
  var timeline=((DefineSpriteTag)file.getCharacter(5283)).getTimeline();
  for(int t=0;t<256;t++){
   var layers=timeline.getFrame(t).layers;
   var all=new TreeMap<>(layers);
   render(t,"source-"+t);
   layers.clear();
   for(var d:all.values()){
    int k=d.depth;
    if(k==8||k==31||k==37||k==1&&t>0||k==36&&!all.containsKey(37))continue;
    if(k==32)layers.put(31,all.get(31));
    layers.put(k,d);
    if(k==1)layers.put(8,all.get(8));
    if(k==36)layers.put(37,all.get(37));
    var m=d.matrix;
    System.out.println(t+" "+k+" "+d.characterId+" "+m.translateX+" "+m.translateY+" "+d.time+" "+d.clipDepth+" "+d.blendMode);
    render(t,t+"-"+k);
    // The shine is clipped to the logo. Evaluate the original moving
    // matrix inside the mask so the clipping edge itself never moves.
    if(k==36&&timeline.getFrame(t+1).layers.containsKey(37)){
     var from=all.get(37).matrix;
     var to=timeline.getFrame(t+1).layers.get(37).matrix;
     int x=from.translateX,y=from.translateY;
     if(x!=to.translateX||y!=to.translateY){
      for(int sub=1;sub<8;sub++){
       from.translateX=x+Math.round((to.translateX-x)*sub/8f);
       from.translateY=y+Math.round((to.translateY-y)*sub/8f);
       render(t,t+"-36-"+sub);
      }
      from.translateX=x;from.translateY=y;
     }
    }
    layers.clear();
   }
   layers.putAll(all);
  }
  System.exit(0);
 }
}
