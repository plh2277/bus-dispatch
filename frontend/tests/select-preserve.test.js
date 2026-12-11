#!/usr/bin/env node
// Unit test for the select-option refresh helper. Mimics native select behavior:
// assigning innerHTML resets selection to the first option unless restored.
const fs = require('fs');
const vm = require('vm');
const path = require('path');

const source = fs.readFileSync(path.join(__dirname, '..', 'js', 'formatters.js'), 'utf8');
const match = source.match(/function updateSelectOptionsPreservingSelection\(select, optionsHtml\) \{[\s\S]*?\n\}/);
if (!match) throw new Error('Không tìm thấy hàm giữ lựa chọn khi cập nhật select.');
const updateOptions = vm.runInNewContext(`(${match[0]})`);

function fakeSelect(initialOptions, selected) {
  const select = {
    _options: initialOptions.map(value => ({ value })),
    _value: selected,
    innerHTMLWrites: 0,
    get options() { return this._options; },
    get value() { return this._value; },
    set value(value) {
      if (this._options.some(option => option.value === value)) this._value = value;
    },
    set innerHTML(markup) {
      this.innerHTMLWrites += 1;
      this._options = [...markup.matchAll(/<option value="([^"]+)"/g)]
        .map(found => ({ value: found[1] }));
      this._value = this._options[0]?.value || '';
    }
  };
  return select;
}

const expandedOptions = '<option value="A">A</option><option value="H">H</option><option value="L">L</option>';
const keepSelected = fakeSelect(['A', 'H', 'L'], 'H');
updateOptions(keepSelected, expandedOptions);
if (keepSelected.value !== 'H') throw new Error(`Lựa chọn H bị đổi thành ${keepSelected.value}`);
updateOptions(keepSelected, expandedOptions);
if (keepSelected.innerHTMLWrites !== 1) throw new Error(`Không được ghi lại innerHTML khi danh sách option không đổi (ghi ${keepSelected.innerHTMLWrites} lần)`);

const removedSelection = fakeSelect(['A', 'H', 'L'], 'H');
updateOptions(removedSelection, '<option value="A">A</option><option value="L">L</option>');
if (removedSelection.value !== 'A') throw new Error(`Khi điểm H không còn hợp lệ phải chọn A, nhận ${removedSelection.value}`);

console.log('FRONTEND_SELECT|PASS|giữ điểm đón đang chọn qua refresh; không ghi lại innerHTML khi options giữ nguyên; fallback khi điểm không còn tồn tại');
