package pl.edu.pg.game.towerdefense.objects;

import java.awt.*;

public class Enemy extends GameObject {

    Enemy(int id, int x, int y, int hp, int width, int height) {
        super(id, x, y, hp, width, height, Color.BLACK);
    }
}
