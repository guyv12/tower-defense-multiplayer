printf '\x0A\x00\x00\x00' > game.map                       # map size = 10 (uint32)
printf '\x03\x00\x00\x00' >> game.map                     # path length = 3 (uint32)

# path: (0,0), (1,0), (2,0)
printf '\x00\x00\x00\x00\x00\x00\x00\x00' >> game.map     # (0,0)
printf '\x01\x00\x00\x00\x00\x00\x00\x00' >> game.map     # (1,0)
printf '\x02\x00\x00\x00\x00\x00\x00\x00' >> game.map     # (2,0)

printf '\x02\x00\x00\x00' >> game.map                     # build spots count = 2 (uint32)

# build spots: (0,1), (1,1)
printf '\x00\x00\x00\x00\x01\x00\x00\x00' >> game.map     # (0,1)
printf '\x01\x00\x00\x00\x01\x00\x00\x00' >> game.map     # (1,1)
