package java_code.experiment3;
import java.util.*;

abstract class shape{
    static double totalPerimeter=0;
    static double totalArea=0;
    public abstract double calcArea();
    public abstract double calcPerimeter();
    protected void register(){
        totalPerimeter+=calcPerimeter();
        totalArea+=calcArea();
    }
}

class circle extends shape{
    private double radius;
    circle(double r){
        this.radius=r;
        register();
    }
    @Override
    public double calcArea() {
        return Math.PI*radius*radius;
    }
    @Override
    public double calcPerimeter(){
        return 2*Math.PI*radius;
    }
    @Override
    public String toString() {
        return String.format("圆(半径=%.2f)，面积是：%.2f，周长是：%.2f",
                radius, calcArea(), calcPerimeter());
    }
}

class square extends shape{
    private double a;
    square(double a){
        this.a=a;
        register();
    }
    @Override
    public double calcArea() {
        return a*a;
    }
    @Override
    public double calcPerimeter(){
        return 4*a;
    }
    @Override
    public String toString() {
        return String.format("正方形(边长=%.2f)，面积是：%.2f，周长是：%.2f",
                a, calcArea(), calcPerimeter());
    }
}

class triangle extends shape{
    private double a,b,c;
    triangle(double a, double b, double c){
        this.a=a;
        this.b=b;
        this.c=c;
        register();
    }
    @Override
    public double calcArea(){
        double p=(a+b+c)/2;
        return Math.sqrt(p*(p-a)*(p-b)*(p-c));
    }
    @Override
    public double calcPerimeter(){
        return a+b+c;
    }
    @Override
    public String toString() {
        return String.format("三角形(边长=%.2f, %.2f, %.2f)，面积是：%.2f，周长是：%.2f",
                a, b, c, calcArea(), calcPerimeter());
    }
}

public class shapes{
    public static void main(String args[]){
        List<shape> shapes=new ArrayList<>();
        shapes.add(new circle(10));
        shapes.add(new square(10));
        shapes.add(new square(20));
        shapes.add(new triangle(10, 10, 10));
        shapes.add(new triangle(10, 10, 15));

        System.out.println("所有图形：");
        for (shape s : shapes) {
            System.out.println(s);
        }
        System.out.printf("面积和是：%.2f%n", shape.totalArea);
        System.out.printf("周长和是：%.2f%n", shape.totalPerimeter);
    }
}