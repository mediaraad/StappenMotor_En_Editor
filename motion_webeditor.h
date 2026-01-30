#ifndef MOTION_WEBEDITOR_H
#define MOTION_WEBEDITOR_H

const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<title>Motion Composer</title>

<!-- jQuery + jQuery UI -->
<script src="https://code.jquery.com/jquery-3.6.0.min.js"></script>
<link rel="stylesheet" href="https://code.jquery.com/ui/1.13.2/themes/base/jquery-ui.css">
<script src="https://code.jquery.com/ui/1.13.2/jquery-ui.min.js"></script>

<style>
body { background:#121212; color:#eee; font-family:Arial; text-align:center; }
h2 { color:#00bfff; }
label { display:block; margin-top:10px; }
button { margin-left:5px; margin-top:5px; }
.block { border:1px solid #444; padding:10px; margin:10px; border-radius:8px; background:#1e1e1e; text-align:left; }
input[type=range] { width:60%; }
span.value { font-weight:bold; margin-left:10px; }
.sliderContainer { margin-top:10px; }
</style>
</head>

<body>
<h2>Motion Composer</h2>

<label>
  SPEED SCALE: <input type="range" min="1" max="10" step="0.1" id="speedScaleSlider" value="3.0">
  <span id="speedScaleVal">3.0</span>
</label>

<label>
  Draairichting override:
  <input type="checkbox" id="dirSwitch" checked>
</label>

<div id="blocksContainer"></div>
<button id="addBlock">+ Block</button>

<h3>Status</h3>
<p>Speed: <span id="statusSpeed">0</span></p>
<p>Direction: <span id="statusDir">Vooruit</span></p>
<div id="currentBlockInfo" style="margin-top:20px; text-align:left;"></div>

<script>
function addBlockDiv(idx, b){
  let html = `<div class="block" data-index="${idx}">
    <label>Type: <select class="blockType">
      <option value="0">CONSTANT</option>
      <option value="1">ENVELOPE</option>
      <option value="2">TREMOR</option>
      <option value="3">PULSE</option>
      <option value="4">CHAOS</option>
      <option value="5">DIR_PLAY</option>
      <option value="6">PAUSE</option>
    </select></label>

    <label>Speed Min: <input type="range" min="50" max="1000" class="minSpeed"><span class="value">${b.minSpeed}</span></label>
    <label>Speed Max: <input type="range" min="50" max="1000" class="maxSpeed"><span class="value">${b.maxSpeed}</span></label>

    <label>Duration Min: <input type="range" min="1" max="20" class="minDuration"><span class="value">${b.minDuration}</span></label>
    <label>Duration Max: <input type="range" min="1" max="20" class="maxDuration"><span class="value">${b.maxDuration}</span></label>

    <label>Randomness: <input type="range" min="0" max="1" step="0.01" class="randomness"><span class="value">${b.randomness}</span></label>
    <label>Intensity: <input type="range" min="0" max="100" class="intensity"><span class="value">${b.intensity}</span></label>

    <button class="removeBlock">- Block</button>
  </div>`;
  $('#blocksContainer').append(html);
}

function loadBlocks(){
  $.getJSON("/getBlocks", function(data){
    $('#blocksContainer').empty();
    data.forEach(function(b, idx){
      addBlockDiv(idx, b);
      let div = $('#blocksContainer .block[data-index="'+idx+'"]');
      div.find('.minSpeed').val(b.minSpeed);
      div.find('.maxSpeed').val(b.maxSpeed);
      div.find('.minDuration').val(b.minDuration);
      div.find('.maxDuration').val(b.maxDuration);
      div.find('.randomness').val(b.randomness);
      div.find('.intensity').val(b.intensity);
      div.find('.blockType').val(b.type);
    });
  });
}

$(function(){
  loadBlocks();

  $('#addBlock').click(function(){
    $.get("/addBlock", function(){ loadBlocks(); });
  });

  $(document).on('click','.removeBlock',function(){
    let idx = $(this).closest('.block').data('index');
    $.get("/removeBlock?index="+idx,function(){ loadBlocks(); });
  });

  // Alleen de span direct naast de slider updaten
  $(document).on('input','.minSpeed, .maxSpeed, .minDuration, .maxDuration, .randomness, .intensity', function(){
    let div = $(this).closest('.block');
    let idx = div.data('index');
    let field = $(this).attr('class').split(' ')[0];
    let value = $(this).val();
    $(this).next('span.value').text(value); // fix: alleen eigen span updaten
    $.get("/setBlock?index="+idx+"&field="+field+"&value="+value);
  });

  $(document).on('change','.blockType',function(){
    let div = $(this).closest('.block');
    let idx = div.data('index');
    let value = $(this).val();
    $.get("/setBlock?index="+idx+"&field=type&value="+value);
  });

  // SPEED SCALE slider
  $('#speedScaleSlider').on('input', function(){
    let val = $(this).val();
    $('#speedScaleVal').text(val);
    $.get("/setSpeedScale?value="+val);
  });

  // Draairichting
  $('#dirSwitch').on('change', function(){
    $.get("/direction?value="+$(this).prop('checked'));
  });

  // Live status
  setInterval(function(){
    $.getJSON("/status", function(data){
      $('#statusSpeed').text(data.stepsPerSec);
      $('#statusDir').text(data.direction);
      $('#currentBlockInfo').html(
        'Block '+data.currentBlock+'<br>'+
        'Type: '+data.type+'<br>'+
        'MinSpeed: '+data.minSpeed+'<br>'+
        'MaxSpeed: '+data.maxSpeed+'<br>'+
        'MinDur: '+data.minDuration+'<br>'+
        'MaxDur: '+data.maxDuration+'<br>'+
        'Randomness: '+data.randomness+'<br>'+
        'Intensity: '+data.intensity
      );
    });
  }, 200);
});
</script>

</body>
</html>
)rawliteral";

#endif
