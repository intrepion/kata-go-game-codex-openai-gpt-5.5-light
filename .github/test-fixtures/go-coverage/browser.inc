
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
