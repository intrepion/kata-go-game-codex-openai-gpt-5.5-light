
test("corrupt save recovery, missed board inputs and resignation",async({page})=>{
 await page.addInitScript(()=>{if(!sessionStorage.seeded){localStorage.setItem('go-game-state','{broken');sessionStorage.seeded='1';}});
 await page.goto(gameUrl);
 expect(await page.evaluate(()=>localStorage.getItem('go-game-state'))).toBeNull();
 const board=page.locator('#board');
 await board.click({position:{x:1,y:1}});
 await expect(page.locator('#move-list li')).toHaveCount(0);
 await page.locator('#resign-button').click();
 await expect(page.locator('#status')).toContainText(/resign/i);
 await expect(page.locator('#pass-button')).toBeDisabled();
 await page.locator('#undo-button').click();
 await expect(page.locator('#pass-button')).toBeEnabled();
});

test("final score paints both colors of territory but leaves shared space neutral", async ({page}) => {
 await page.addInitScript(() => {
   const fill = CanvasRenderingContext2D.prototype.fillRect;
   window.territoryPaint = [];
   CanvasRenderingContext2D.prototype.fillRect = function (x,y,w,h) {
     if (w===12 && h===12) window.territoryPaint.push(this.fillStyle);
     return fill.call(this,x,y,w,h);
   };
 });
 await page.goto(gameUrl);
 await page.locator("#board-size").selectOption("19");
 await page.locator("#setup-form button[type=submit]").click();
 const board = page.locator("#board");
 const box = await board.boundingBox();
 const margin = 44 * box.width / 760;
 const gap = (box.width - 2 * margin) / 18;
 for (const [x,y] of [[1,0],[17,18],[0,1],[18,17]]) {
   await board.click({position:{x:margin+x*gap,y:margin+y*gap}});
 }
 await board.click({position:{x:margin+8.48*gap,y:margin+8.48*gap}});
 await expect(page.locator("#move-list li")).toHaveCount(4);
 await page.locator("#pass-button").click();
 await page.locator("#pass-button").click();
 await expect(page.locator("#score-summary")).toContainText("Black 3.0 - White 9.5");
 await expect(page.locator("#move-list li").last()).toHaveText("White pass");
 const {cornerA,cornerB,center,paints} = await page.evaluate(() => {
   const { territory } = window.goGameUI.game.snapshot().result;
   return {cornerA:territory[0][0],cornerB:territory[18][18],center:territory[9][9],paints:window.territoryPaint};
 });
 expect(cornerA).toBe(1);
 expect(cornerB).toBe(2);
 expect(center).toBe(0);
 expect(new Set(paints)).toEqual(new Set(["rgba(20, 18, 15, 0.24)","rgba(255, 255, 255, 0.46)"]));
});

test("a browser without storage still supports play and undo", async ({page}) => {
 await page.addInitScript(() => Object.defineProperty(window,"localStorage",{value:undefined}));
 await page.goto(gameUrl);
 const board = page.locator("#board");
 const box = await board.boundingBox();
 await board.click({position:{x:box.width/2,y:box.height/2}});
 await expect(page.locator("#move-list li")).toHaveText(["Black E5"]);
 await page.locator("#undo-button").click();
 await expect(page.locator("#move-list li")).toHaveCount(0);
 await expect(page.locator("#status")).toContainText("Black to play");
});
