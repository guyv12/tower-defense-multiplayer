package pl.edu.pg.game.towerdefense;

public class Camera {

    private final int x, y;
    private int width, height;


    //----------------------- Constructors --------------------------

    public Camera(int width, int height) {
        this.width = width;
        this.height = height;
        this.x = 0;
        this.y = 0;
    }


    //---------------------- Getters Setters ------------------------

    public int getX() {
        return x;
    }

    public int getY() {
        return y;
    }

    public int getWidth() {
        return width;
    }

    public int getHeight() {
        return height;
    }


    //-------------------- Gameplay Functions -----------------------

    public void update() {
        /* some zooming? */
    }
}
