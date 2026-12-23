
class ByteArrayConverter:
        def ToSwig(swigBytes, pyBytes, count):
            for i in range(min(count, len(pyBytes))):
                swigBytes[i] = pyBytes[i]

        def FromSwig(swigBytes, count):
            pyBytes = []
            for i in range(count):
                pyBytes.append(swigBytes[i])
            return pyBytes
