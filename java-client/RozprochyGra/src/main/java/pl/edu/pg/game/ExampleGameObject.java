package pl.edu.pg.game;

import java.awt.*;

public class ExampleGameObject {

    private final int id;

    private int hp;

    private int x;
    private int y;
    private final Color color;


    public ExampleGameObject(int id, int x, int y, int hp, Color color) {
        this.id = id;

        this.hp = hp;

        this.x = x;
        this.y = y;
        this.color = color;
    }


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
}
