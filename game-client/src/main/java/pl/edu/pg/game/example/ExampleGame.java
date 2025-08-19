package pl.edu.pg.game.example;

import pl.edu.pg.connection.Connection;

import java.awt.*;
import java.awt.event.*;
import java.util.HashMap;
import java.util.Map;


public class ExampleGame implements KeyListener {

    // To be changed
    private final int myObjId;
    private final Color myColor;

    private final int gridSize;
    private final int cellSize;
    private final Map<Integer, ExampleGameObject> gameObjects;

    private final Connection connection;


    //----------------------- Constructors --------------------------

    public ExampleGame(int id, Color color, int gridSize, int cellSize, Connection connection) {
        // To be deleted asap
        this.myObjId = id;
        this.myColor = color;

        this.gridSize = gridSize;
        this.cellSize = cellSize;

        this.gameObjects = new HashMap<>();
        this.gameObjects.put(id, new ExampleGameObject(id, 50, 50, 100, cellSize, cellSize, color));

        this.connection = connection;
         try {
            connection.sendSpawn(1, (short)100, 50, 50);
         } catch (Exception e) {
            System.err.println(e.getMessage());
         }
    }


    //---------------------- Getters Setters ------------------------

    public int getGridSize() {
        return gridSize;
    }

    public int getCellSize() {
        return cellSize;
    }

    public Color getColor() {
        return myColor;
    }

    public Map<Integer, ExampleGameObject> getGameObjects() {
        return gameObjects;
    }


    //---------------------- Render Functions -----------------------

    public void render(Graphics2D g) {
        for (ExampleGameObject obj : gameObjects.values())
            obj.render(g);
    }


    //------------------- Modify Data Functions ---------------------

    public void interpolateData() {
        /* To be done */
    }


    public void modifyGameData(ExampleGameObject gameObject) {
        if (!gameObjects.containsKey(gameObject.getId())) {
            gameObjects.put(gameObject.getId(), gameObject);
            return;
        }

        ExampleGameObject modObj = gameObjects.get(gameObject.getId());
        modObj.setX(gameObject.getX());
        modObj.setY(gameObject.getY());
    }


    //--------------------- Gameplay Functions ----------------------

    @Override
    public void keyPressed(KeyEvent event) {
        // again to change
        ExampleGameObject myObj = gameObjects.get(myObjId);

        switch (event.getKeyCode()) {
            case KeyEvent.VK_W -> myObj.setY(Math.max(0, myObj.getY() - 1));
            case KeyEvent.VK_S -> myObj.setY(Math.min(gridSize - 1, myObj.getY() + 1));
            case KeyEvent.VK_A -> myObj.setX(Math.max(0, myObj.getX() - 1));
            case KeyEvent.VK_D -> myObj.setX(Math.min(gridSize - 1, myObj.getX() + 1));
        }

        try {
            connection.sendMoveTest(myObjId, myObj.getX(), myObj.getY());
        } catch (Exception e) {
            System.err.println("Error: " + e);
        }
    }

    @Override
    public void keyTyped(KeyEvent e) {}

    @Override
    public void keyReleased(KeyEvent e) {}
}
