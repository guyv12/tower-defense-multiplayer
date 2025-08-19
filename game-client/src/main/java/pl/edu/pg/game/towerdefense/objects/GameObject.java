package pl.edu.pg.game.towerdefense.objects;

import java.awt.*;

public abstract class GameObject {

    protected final int id;

    protected int hp;

    protected int x;
    protected int y;


    protected final int width;
    protected final int height;
    protected final Color color;


    //----------------------- Constructors --------------------------

    protected GameObject(int id, int x, int y, int hp, int width, int height, Color color) {
        this.id = id;

        this.hp = hp;

        this.x = x;
        this.y = y;


        this.width = width;
        this.height = height;
        this.color = color;
    }


    //---------------------- Getters Setters ------------------------

    public int getId() {
        return id;
    }

    public int getHp() {
        return hp;
    }

    public int getX() {
        return x;
    }

    public int getY() {
        return y;
    }

    public Color getColor() {
        return color;
    }


    public void setHp(int hp) {
        this.hp = hp;
    }

    public void setX(int x) {
        this.x = x;
    }

    public void setY(int y) {
        this.y = y;
    }


    //------------------------- Functions ---------------------------

    public void render(Graphics2D g) {
        g.setColor(color);

        g.fillRect(x, y, width, height);
    }
}
