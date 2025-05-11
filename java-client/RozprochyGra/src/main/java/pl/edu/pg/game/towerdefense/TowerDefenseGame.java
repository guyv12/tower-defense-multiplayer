package pl.edu.pg.game.towerdefense;

import pl.edu.pg.connection.Connection;
import pl.edu.pg.game.towerdefense.records.GameConfig;

import java.awt.*;
import java.awt.event.*;
import java.util.HashMap;
import java.util.Map;


public class TowerDefenseGame implements KeyListener {

    private final int playerId;
    private final GridMap map;
    private final Camera camera;

    private final Map<Integer, PlayerState> playerStates;
    private PlayerState currentState;

    private final Connection connection;


    //----------------------- Constructors --------------------------

    public TowerDefenseGame(GameConfig config, Camera camera, Connection connection) {
        this.playerId = config.playerId();
        this.map = config.map();

        this.camera = camera;

        this.playerStates = new HashMap<>();
        for (int player = 1; player <= 4; player++) {
            this.playerStates.put(player, new PlayerState(player));
        }

        this.currentState = playerStates.get(playerId);

        this.connection = connection;
    }


    //---------------------- Render Functions -----------------------

    public void render(Graphics2D g) {
        g.translate(-camera.getX(), -camera.getY());
        map.render(g);
        currentState.render(g);
        g.translate(camera.getX(), camera.getY());
    }


    //------------------- Modify Data Functions ---------------------

    public void modifyGameData() {
       /* To be done */
    }


    //--------------------- Gameplay Functions ----------------------

    @Override
    public void keyPressed(KeyEvent event) {
        switch (event.getKeyCode()) {
            case KeyEvent.VK_1 -> changeState(1);
            case KeyEvent.VK_2 -> changeState(2);
            case KeyEvent.VK_3 -> changeState(3);
            case KeyEvent.VK_4 -> changeState(4);
        }
    }

    @Override
    public void keyTyped(KeyEvent e) {}

    @Override
    public void keyReleased(KeyEvent e) {}


    private void changeState(int stateId) {
        currentState.setVisibility(false);
        currentState = playerStates.get(stateId);
        currentState.setVisibility(true);
    }
}
