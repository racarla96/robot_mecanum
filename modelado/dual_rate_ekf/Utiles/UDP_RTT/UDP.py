import configparser
import csv
import time
import socket
import os

def UDP_PING(host, port, sending_time, iterations, payload):
    csv_list = []

    pong_address_port = (host, port)

    base_message = bytearray(payload)

    ping_socket = socket.socket(family=socket.AF_INET, type=socket.SOCK_DGRAM)
    ping_socket.settimeout(sending_time - sending_time * 0.1)

    next_delta_period_us = sending_time * 1000000
    period_us = time.perf_counter_ns() // 1000
    next_period_us = time.perf_counter_ns() // 1000 + next_delta_period_us
    print(period_us)
    print(next_period_us)
    for i in range(1, iterations+1):
        time_stamp_us = time.perf_counter_ns() // 1000

        send_time = time_stamp_us
        send_message_prefix = str.encode(str(i)) + str.encode(",")
        end_idx = payload-len(send_message_prefix)
        send_message = send_message_prefix + base_message[1:end_idx+1]
        #print(len(send_message))
        #print(send_message)
        ping_socket.sendto(send_message, pong_address_port)

        # Receive the client packet along with the address it is coming from
        recv_message = ''
        try:
            recv_message, recv_addr = ping_socket.recvfrom(1024)
            #print(recv_message)
            check = recv_message.decode("utf-8").split(",")
            if int(check[0]) != i: # Avoid packet disorder
                recv_message = ''
        except socket.error as e:
            #print(e)
            pass
        time_stamp_us = time.perf_counter_ns() // 1000
        recv_time = 0
        if recv_message != '':
            recv_time = time.perf_counter_ns() // 1000
        csv_list.append([i, send_time, recv_time, (recv_time - send_time)])

        time_stamp_us = time.perf_counter_ns() // 1000
        delta_sleep = (next_period_us - time_stamp_us) / 1000000.0
        #print(delta_sleep)
        if delta_sleep > 0:
            #print(delta_sleep)
            time.sleep(delta_sleep)
        next_period_us += next_delta_period_us
    ping_socket.close()


    #csv_list.pop(len(csv_list)-1)
    #csv_list.pop(0)

    csv_headers = ['ID', 'send_time(us)', 'recv_time(us)', 'delta_loop(us)', 'delta_ping_pong(us)']
    a_file = open("sample.csv", "w", newline='', encoding='utf-8')
    a_csv = csv.writer(a_file)
    a_csv.writerow(csv_headers)
    a_csv.writerows(csv_list)
    a_file.close()

def UDP_PONG(port):
    pong_socket = socket.socket(family=socket.AF_INET, type=socket.SOCK_DGRAM)
    pong_socket.bind(('', port))
    while True:
        recv_message, recv_addr = pong_socket.recvfrom(1024)
        pong_socket.sendto(recv_message, recv_addr)
    pong_socket.close()

def main():
    print("")

    config = configparser.ConfigParser()

    try:
        with open('config.ini'):
            print("Reading config.ini")

        config.read("config.ini")
        try:
            profile = config['COMMON']['profile']
            host = config['COMMON']['host']
            port = int(config['COMMON']['port'])
            sending_time = float(config['COMMON']['sending_time(s)'])
            iterations = int(config['COMMON']['iterations'])
            payload = int(config['COMMON']['payload(bytes)'])

            print("Read succesfully.")

            if profile == "PING":
                print("")
                print("Running the profile " + profile + ".")
                time.sleep(1)
                UDP_PING(host, port, sending_time, iterations, payload)

            elif profile == "PONG":
                print("")
                print("Running the profile " + profile + ".")
                time.sleep(1)
                UDP_PONG(port)

            else:
                print("")
                print("Error. Profile not found.")

        except (IOError, KeyError) as e:
            print(e)
            print("")
            print("Error reading config.ini.")
            print("Check errors or")
            print("remove config.ini and modify the default config file generated.")

    except IOError:
        print("The file config.ini not found.")
        print("Creating a default config file.")

        if not config.has_section("COMMON"):
            config.add_section("COMMON")
            config.set("COMMON", "profile", "PING")
            config.set("COMMON", "host", "127.0.0.1")
            config.set("COMMON", "port", "19960")
            config.set("COMMON", "sending_time(s)", "0.2")
            config.set("COMMON", "iterations", "10")
            config.set("COMMON", "payload(bytes)", "16")

        with open("config.ini", 'w') as configfile:
            config.write(configfile)

        print("Configuration written.")
        print("")
        print("Modify config.ini with the desired configuration parameters")
        print("and execute another time the program.")

# Punto de inicio del programa
if __name__ == "__main__":
    main()  # LLamada a la función main