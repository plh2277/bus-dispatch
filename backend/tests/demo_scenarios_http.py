"""Run against a disposable server/database: python demo_scenarios_http.py PORT."""
import json, sys, urllib.request, urllib.parse
base = 'http://127.0.0.1:'+sys.argv[1]+'/api/'
def post(path, **fields):
    return json.load(urllib.request.urlopen(base+path, urllib.parse.urlencode(fields).encode()))['dashboard']
def waiting(d):
    return {w['personId']:w for s in d['stations'] for w in s['waiting']}
def logs():
    return json.load(urllib.request.urlopen(base+'logs'))['events']
def check(d):
    assert not d['automatic']
    assert all(t['freeSeats']+t['passengers']==t['capacity'] for t in d['trips'])
d=post('scenario',scenario='priority'); check(d); assert len(waiting(d))==4
assert d['trips'][0]['freeSeats']==2
d=post('tick',seconds=30); check(d); assert set(waiting(d))=={'DEMO-01','DEMO-02'}
assert any('DEMO-04, DEMO-03' in e['message'] for e in logs() if e['type']=='PASSENGER_BOARD')
post('scenario',scenario='priority');post('mode',mode='FIFO');d=post('tick',seconds=30);check(d);assert set(waiting(d))=={'DEMO-03','DEMO-04'}
d=post('scenario',scenario='starvation');check(d);assert all(w['assignedTripId']=='CX-01' for w in waiting(d).values())
d=post('tick',seconds=30);check(d);assert all(w['priority']==3 and w['assignedTripId']=='CX-02' for w in waiting(d).values())
d=post('tick',seconds=15);check(d);assert set(waiting(d))=={'DEMO-02'} and waiting(d)['DEMO-02']['priority']==2
assert any('DEMO-01' in e['message'] and e['tripId']=='CX-02' for e in logs() if e['type']=='PASSENGER_BOARD')
assert len([e for e in logs() if e['type']=='PASSENGER_BOOST'])==3
try:post('scenario',scenario='invalid');raise AssertionError('invalid scenario accepted')
except urllib.error.HTTPError as e:assert e.code==400
d=json.load(urllib.request.urlopen(base+'dashboard'));assert d['simElapsedSeconds']==45
d=post('scenario',scenario='normal');check(d);assert len(d['trips'])==5 and d['waitingCount']==30 and d['simElapsedSeconds']==0
print('PASS: Priority, FIFO, anti-starvation, seat invariant, pause, invalid scenario, normal reset')
