package pl.edu.pg.panels;

import pl.edu.pg.connection.Connection;
import pl.edu.pg.game.ExampleGame;

import javax.swing.*;
import java.awt.*;


public class GamePanel extends JPanel {

    private ExampleGame game;
    private final Timer repaintTimer;


    public GamePanel(int width, int height) {
        this.setPreferredSize(new Dimension(width, height));
        this.setBackground(Color.BLACK);
        this.setFocusable(true);

        repaintTimer = new Timer(1000 / 60, _ -> repaint());
    }


    public void startGame(Connection connection) {
        game = new ExampleGame(1, Color.BLUE, 100, 30, connection);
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
