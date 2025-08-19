package pl.edu.pg.panels;

import pl.edu.pg.connection.Connection;
import pl.edu.pg.game.towerdefense.Camera;
import pl.edu.pg.game.towerdefense.records.GameConfig;
import pl.edu.pg.game.towerdefense.TowerDefenseGame;

import javax.swing.*;
import java.awt.*;


public class GamePanel extends JPanel {

    private TowerDefenseGame game;
    private final Timer repaintTimer;


    public GamePanel(int width, int height) {
        this.setPreferredSize(new Dimension(width, height));
        this.setBackground(Color.BLACK);
        this.setFocusable(true);

        repaintTimer = new Timer(1000 / 60, _ -> repaint());
    }


    public void startGame(GameConfig config, Connection connection) {
        game = new TowerDefenseGame(config, new Camera(getWidth(), getHeight()), connection);
        this.addKeyListener(game);
        this.requestFocusInWindow();
        repaintTimer.start();
    }


    @Override
    protected void paintComponent(Graphics g) {
        super.paintComponent(g);

        if (game != null)
            game.render((Graphics2D) g);
    }
}
