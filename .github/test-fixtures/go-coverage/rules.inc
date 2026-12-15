
test("resignation is final until undo, and completed saves are independent",()=>{
 const g=new GoGame({size:9});
 assert.equal(g.play(-1,0).ok,false);
 assert.deepEqual(g.libertiesAt(-1,0),[]);
 g.resign();
 assert.equal(g.snapshot().gameOver,true);
 assert.equal(g.play(0,0).ok,false);
 assert.equal(g.pass().ok,false);
 assert.equal(g.resign().ok,false);
 const saved=g.serialize();
 const fresh=new GoGame();fresh.restore(saved);
 assert.deepEqual(JSON.parse(JSON.stringify(fresh.snapshot())),JSON.parse(JSON.stringify(g.snapshot())));
 assert.equal(g.undo().ok,true);
 assert.equal(g.snapshot().gameOver,false);
 assert.equal(g.undo().ok,false);
});

test("owned territory and legacy restore with missing optional bookkeeping",()=>{
 for(const color of [constants.BLACK,constants.WHITE]){
  const g=new GoGame({size:9}); const saved=g.serialize();
  saved.board[0][0]=color;
  for(const k of ['positionHistory','undoStack','lastCaptures','consecutivePasses','message'])delete saved[k];
  g.restore(saved);
  assert.match(g.snapshot().message,/to play/);
  const score=g.scoreGame();
  assert.equal(score.winner,color);assert.equal(score.territory[8][8],color);
  g.pass();g.pass();
  const entire=g.serialize(); const fresh=new GoGame();fresh.restore(entire);
  entire.result.territory[8][8]=constants.EMPTY;
  assert.equal(fresh.snapshot().result.territory[8][8],color);
 }
});

test("board defaults and connected strings do not duplicate stones or liberties", () => {
  const g = new GoGame({ size: 11, komi: Infinity });
  assert.equal(g.snapshot().size, 9);
  assert.equal(g.snapshot().komi, 6.5);
  assert.equal(g.newGame().moveHistory.length, 0);
  for (const [x,y] of [[0,0],[8,8],[1,0],[7,8],[0,1],[8,7],[1,1]]) {
    assert.equal(g.play(x,y).ok, true);
  }
  const group = g.collectGroup(0,0);
  assert.deepEqual(group.stones.map(({x,y}) => `${x},${y}`).sort(), ["0,0","0,1","1,0","1,1"]);
  assert.deepEqual(g.libertiesAt(1,1).map(({x,y}) => `${x},${y}`).sort(), ["0,2","1,2","2,0","2,1"]);
});

test("restoring a ko save preserves the marked point and does not alias it", () => {
  const g = new GoGame();
  for (const [x,y] of [[1,0],[2,0],[0,1],[3,1],[1,2],[2,2],[4,4],[1,1],[2,1]]) {
    assert.equal(g.play(x,y).ok, true);
  }
  const saved = g.serialize();
  assert.deepEqual(saved.koPoint,{x:1,y:1});
  const restored = new GoGame();
  restored.restore(saved);
  saved.koPoint.x = 8;
  assert.deepEqual(restored.snapshot().koPoint,{x:1,y:1});
  assert.match(restored.play(1,1).reason,/ko/);
});

test("older resignation results without a territory map stay readable", () => {
  const g = new GoGame();
  g.resign();
  const record = g.serialize();
  record.result.territory = null;
  const restored = new GoGame();
  restored.restore(record);
  assert.equal(restored.snapshot().result.territory, null);
  assert.equal(restored.serialize().result.territory, null);
  assert.equal(restored.snapshot().result.winner, constants.WHITE);
});
