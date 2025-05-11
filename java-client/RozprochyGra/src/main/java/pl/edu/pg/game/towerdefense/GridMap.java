package pl.edu.pg.game.towerdefense;

import pl.edu.pg.game.towerdefense.objects.Tile;
import pl.edu.pg.game.towerdefense.records.Coord;

import java.awt.*;
import java.util.List;


public class GridMap {

    private final int gridSize;
    private final int cellSize;

    private Tile[][] tiles;


    //----------------------- Constructors --------------------------

    public GridMap(int gridSize, int cellSize) {
        this.gridSize = gridSize;
        this.cellSize = cellSize;

        this.tiles = new Tile[gridSize][gridSize];
    }


    public void init(int spawnX, int spawnY, int endX, int endY,
                    List<Coord> path, List<Coord> buildSpots) {

        for (int y = 0; y < gridSize; y++)
            for (int x = 0; x < gridSize; x++)
                tiles[y][x] = Tile.EMPTY;

        for (Coord c : path)
            tiles[c.y()][c.x()] = Tile.PATH;

        tiles[spawnY][spawnX] = Tile.SPAWN;
        tiles[endY][endX] = Tile.END;

        for (Coord c : buildSpots)
            tiles[c.y()][c.x()] = Tile.TOWER_PLACEMENT;
    }


    public void render(Graphics2D g) {
        for (int x = 0; x < tiles.length; x++) {
            for (int y = 0; y < tiles[0].length; y++)
                tiles[x][y].render(g, x, y, cellSize);
        }
    }
}
