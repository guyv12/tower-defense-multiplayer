package pl.edu.pg.panels;

import javax.swing.*;
import java.awt.*;


public class MenuPanel extends JPanel {

    private final JButton startButton;


    public MenuPanel(int width, int height, Runnable runGame) {
        this.setPreferredSize(new Dimension(width, height));
        this.setBackground(Color.BLUE);
        this.setFocusable(true);

        this.startButton = new JButton("Start Game");

        startButton.setPreferredSize(new Dimension(200, 50));
        setLayout(new BorderLayout());
        startButton.addActionListener(_ -> runGame.run());

        add(startButton, BorderLayout.CENTER);
    }
}
