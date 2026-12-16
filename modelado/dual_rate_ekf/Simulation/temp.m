ZJ1 = zeros(1,length(simulation));
ZJ2 = zeros(1,length(simulation));
ZJ3 = zeros(1,length(simulation));
for i=1:length(simulation)
ZJ1(i) = simulation(i).J1;
ZJ2(i) = simulation(i).J2;
ZJ3(i) = simulation(i).J3;
end

ZJ1
ZJ2
ZJ3
