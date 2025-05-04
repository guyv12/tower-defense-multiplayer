package pl.edu.pg.game;

import pl.edu.pg.connection.GameConnection;

import javax.swing.*;
import java.awt.*;
import java.awt.event.*;
import java.util.HashMap;
import java.util.Map;


public class ExampleGame extends JPanel implements KeyListener {

    // To be changed
    private final int myObjId;
    private final Color myColor;

    private final int gridSize;
    private final int cellSize;
    private final Map<Integer, ExampleGameObject> gameObjects;
    private GameConnection gameConnection;


    public ExampleGame(int id, Color color, int gridSize, int cellSize) {
        // To be deleted asap
        this.myObjId = id;
        this.myColor = color;

        this.gridSize = gridSize;
        this.cellSize = cellSize;

        this.gameObjects = new HashMap<>();
        this.gameObjects.put(id, new ExampleGameObject(id, 50, 50, 100, color));

        try {
            this.gameConnection = new GameConnection("localhost", 2000);
            gameConnection.launchGameConnection(this);
            // TO CHANGE
            gameConnection.sendSpawn(1, (short)100, 50 ,50);
        } catch (Exception e) {
            System.err.println("Error: " + e);
        }

        setPreferredSize(new Dimension(gridSize * cellSize, gridSize * cellSize));
        setBackground(Color.BLACK);
        setFocusable(true);
        addKeyListener(this);

        Timer timer = new Timer(1000 / 60, _ -> repaint());
        timer.start();
    }


    @Override
    public void paint(Graphics g) {
        super.paintComponent(g);

        for (ExampleGameObject object : gameObjects.values()) {
            g.setColor(object.getColor());
            g.fillRect(object.getX() * cellSize, object.getY() * cellSize, cellSize, cellSize);
        }
    }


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
            gameConnection.sendMoveTest(myObjId, myObj.getX(), myObj.getY());
        } catch (Exception e) {
            System.err.println("Error: " + e);
        }
    }

    @Override
    public void keyTyped(KeyEvent e) {}

    @Override
    public void keyReleased(KeyEvent e) {}


    public Color getColor() {
        return myColor;
    }


    public Map<Integer, ExampleGameObject> getGameObjects() {
        return gameObjects;
    }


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
}
