import sys,gzip,numpy as np,struct,json
sys.path.insert(0,'/home/claude/vendor/nets')
from proto import net_pb2
def L(l):
    if not l.params: return None
    a=np.frombuffer(l.params,'<u2').astype(np.float64)/65535; return (a*(l.max_val-l.min_val)+l.min_val).astype(np.float32)
def fold(c):
    w=L(c.weights);b=L(c.biases);m=L(c.bn_means)
    if m is None: return w,b
    sd=1/np.sqrt(L(c.bn_stddivs)+1e-5);be=L(c.bn_betas);ga=L(c.bn_gammas)
    if ga is None: ga=np.ones_like(m)
    if be is None: be=np.zeros_like(m)
    o=len(m); return (w.reshape(o,-1)*(ga*sd)[:,None]).ravel(), be-ga*m*sd
def run(src,dst,value):
    n=net_pb2.Net();n.ParseFromString(gzip.open(src).read());w=n.weights
    T=[] # (kind,array,rows)
    def conv(c): a,b=fold(c);T.append(('q',a,len(b)));T.append(('f',b,0))
    def fc(a,b): T.append(('q',L(a),len(L(b))));T.append(('f',L(b),0))
    conv(w.input)
    for r in w.residual: conv(r.conv1);conv(r.conv2);fc(r.se.w1,r.se.b1);fc(r.se.w2,r.se.b2)
    conv(w.policy1);conv(w.policy)
    if value: conv(w.value);fc(w.ip1_val_w,w.ip1_val_b);fc(w.ip2_val_w,w.ip2_val_b)
    C=len(L(w.input.bn_means));SE=len(L(w.residual[0].se.b1))
    out=struct.pack('<4sHHHH',b'LNN1',C,len(w.residual),SE,1 if value else 0)
    for k,a,rows in T:
        if k=='f': out+=a.astype('<f2').tobytes()
        else:
            m=a.reshape(rows,-1);s=np.abs(m).max(1)/127;s[s==0]=1e-9
            q=np.clip(np.rint(m/s[:,None]),-127,127).astype(np.int8);out+=s.astype('<f4').tobytes()+q.tobytes()
    open(dst,'wb').write(out);print(dst,C,len(w.residual),len(out))
if __name__=="__main__": run('elite.pb.gz','leela-elite.bin',True)
if __name__=="__main__":
  for r in range(1100,2000,100): run(f'maia-{r}.pb.gz',f'maia-{r}.bin',False)
