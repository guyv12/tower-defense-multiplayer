package pl.edu.pg.game.towerdefense;

import pl.edu.pg.game.towerdefense.objects.*;
import pl.edu.pg.game.towerdefense.records.PlayerInfo;

import java.awt.*;
import java.util.ArrayList;

public class PlayerState {

    private PlayerInfo playerInfo;

    private int playerHp;

    private final ArrayList<Enemy> enemies;
    private final ArrayList<Tower> towers;

    private boolean visible;

    //----------------------- Constructors --------------------------

    PlayerState(int playerId) {
        playerInfo = new PlayerInfo(playerId);

        this.playerHp = 10;
        this.enemies = new ArrayList<>();
        this.towers = new ArrayList<>();

        this.visible = false;
    }


    //---------------------- Getters Setters ------------------------

    public void setVisibility(boolean visible) {
        this.visible = visible;
    }


    //---------------------- Render Functions -----------------------

    public void render(Graphics2D g) {
        renderSymbol(g);

        for (Enemy enemy : enemies)
            enemy.render(g);

        for (Tower tower : towers)
            tower.render(g);
    }


    private void renderSymbol(Graphics2D g) {
        g.setColor(playerInfo.playerColor());
        g.fillOval(1200, 50, 50, 50);
    }


    //------------------- Modify Data Functions ---------------------

    public void interpolateData() {
        /* To be done */
    }


    public void modifyGameData() {
       /* To be done */
    }
}
