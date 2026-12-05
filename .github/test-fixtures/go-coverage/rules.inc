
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
