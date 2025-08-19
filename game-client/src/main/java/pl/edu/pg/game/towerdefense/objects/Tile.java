package pl.edu.pg.game.towerdefense.objects;

import java.awt.*;

public enum Tile {

    EMPTY(Color.GRAY),
    SPAWN(Color.BLUE),
    PATH(Color.GREEN),
    TOWER_PLACEMENT(Color.ORANGE),
    END(Color.RED);

    private final Color color;


    //----------------------- Constructors --------------------------

    Tile(Color color) {
        this.color = color;
    }


    //---------------------- Render Functions -----------------------

    public void render(Graphics2D g, int x, int y, int size) {
        g.setColor(color);
        g.fillRect(x * size, y * size, size, size);
    }
}
